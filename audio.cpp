#include "audio.hpp"
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <ksmedia.h>
#include <cstring>

IMMDeviceEnumerator *g_pEnumerator = nullptr;
IMMDevice *g_pDevice = nullptr;
IAudioClient *g_pAudioClient = nullptr;
IAudioCaptureClient *g_pCaptureClient = nullptr;
WAVEFORMATEX *g_pwfx = nullptr;
HANDLE g_hAudioEvent = nullptr;

template <class T>
void SafeReleaseAudio(T** ppT) {
    if (*ppT) {
        (*ppT)->Release();
        *ppT = nullptr;
    }
}

bool InitAudio() {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hr) && hr != RPC_E_CHANGED_MODE) {
        return false;
    }

    g_hAudioEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!g_hAudioEvent) {
        return false;
    }

    hr = CoCreateInstance(
        __uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
        __uuidof(IMMDeviceEnumerator), (void **)&g_pEnumerator
    );
    if (FAILED(hr)) return false;

    // Берём устройство воспроизведения по умолчанию для Loopback-захвата
    hr = g_pEnumerator->GetDefaultAudioEndpoint(eRender, eConsole, &g_pDevice);
    if (FAILED(hr)) return false;

    hr = g_pDevice->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, (void **)&g_pAudioClient);
    if (FAILED(hr)) return false;

    hr = g_pAudioClient->GetMixFormat(&g_pwfx);
    if (FAILED(hr)) return false;

    // Буфер на 100 мс (в единицах по 100 наносекунд)
    REFERENCE_TIME hnsRequestedDuration = 1000000;

    // Обязательно передаём LOOPBACK и EVENTCALLBACK
    hr = g_pAudioClient->Initialize(
        AUDCLNT_SHAREMODE_SHARED,
        AUDCLNT_STREAMFLAGS_LOOPBACK | AUDCLNT_STREAMFLAGS_EVENTCALLBACK,
        hnsRequestedDuration,
        0,
        g_pwfx,
        nullptr
    );
    if (FAILED(hr)) return false;

    hr = g_pAudioClient->SetEventHandle(g_hAudioEvent);
    if (FAILED(hr)) return false;

    hr = g_pAudioClient->GetService(__uuidof(IAudioCaptureClient), (void **)&g_pCaptureClient);
    if (FAILED(hr)) return false;

    hr = g_pAudioClient->Start();
    if (FAILED(hr)) return false;

    return true;
}

void CleanupAudio() {
    if (g_pAudioClient) {
        g_pAudioClient->Stop();
    }
    SafeReleaseAudio(&g_pCaptureClient);
    SafeReleaseAudio(&g_pAudioClient);
    SafeReleaseAudio(&g_pDevice);
    SafeReleaseAudio(&g_pEnumerator);

    if (g_pwfx) {
        CoTaskMemFree(g_pwfx);
        g_pwfx = nullptr;
    }
    if (g_hAudioEvent) {
        CloseHandle(g_hAudioEvent);
        g_hAudioEvent = nullptr;
    }
    CoUninitialize();
}

HANDLE GetAudioEventHandle() {
    return g_hAudioEvent;
}

bool ReadAudioSamples(float *outSamples) {
    std::memset(outSamples, 0, DFT_WINDOW_SIZE * sizeof(float));
    if (!g_pCaptureClient || !g_pwfx) return false;

    UINT32 packetLength = 0;
    HRESULT hr = g_pCaptureClient->GetNextPacketSize(&packetLength);
    if (FAILED(hr) || packetLength == 0) {
        return false;
    }

    size_t collected = 0;
    bool hasRealAudio = false;
    UINT16 channels = g_pwfx->nChannels;

    while (packetLength > 0) {
        BYTE *pData = nullptr;
        UINT32 numFramesAvailable = 0;
        DWORD flags = 0;

        hr = g_pCaptureClient->GetBuffer(&pData, &numFramesAvailable, &flags, nullptr, nullptr);
        if (FAILED(hr)) break;

        if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT) && pData != nullptr) {
            hasRealAudio = true;
            const float *floatData = reinterpret_cast<const float *>(pData);

            for (UINT32 i = 0; i < numFramesAvailable && collected < DFT_WINDOW_SIZE; i++) {
                float mono = 0.0f;
                for (UINT16 ch = 0; ch < channels; ++ch) {
                    mono += floatData[i * channels + ch];
                }
                outSamples[collected++] = mono / static_cast<float>(channels);
            }
        }

        g_pCaptureClient->ReleaseBuffer(numFramesAvailable);
        hr = g_pCaptureClient->GetNextPacketSize(&packetLength);
        if (FAILED(hr)) break;
    }

    return hasRealAudio;
}
