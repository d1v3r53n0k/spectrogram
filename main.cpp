#include "graphics.hpp"
#include "audio.hpp"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#define WC_MAINCLASS    TEXT("AudioSpectrogram")

LRESULT CALLBACK WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

int WINAPI wWinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPWSTR lpCmdLine,
    int nCmdShow
) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    WNDCLASSEX wcex = {0};
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.lpfnWndProc = WindowProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground = NULL;
    wcex.lpszClassName = WC_MAINCLASS;

    if (!RegisterClassEx(&wcex)) {
        return 1;
    }

    HWND hWnd = CreateWindowEx(
        0,
        WC_MAINCLASS,
        TEXT("Audio Spectrogram"),
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        800,
        600,
        NULL,
        NULL,
        hInstance,
        NULL
    );
    
    if (!hWnd) {
        return 1;
    }

    if(!InitGraphics(hWnd) || !InitAudio()) {
        return 1;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    HANDLE hAudioEvent = GetAudioEventHandle();
    float audioSamples[DFT_WINDOW_SIZE] = {0.0f};
    uint16_t emptyBins[SPECTROGRAM_HEIGHT] = {0};

    bool running = true;
    while (running) {
        DWORD waitResult = MsgWaitForMultipleObjects(1, &hAudioEvent, FALSE, 16, QS_ALLINPUT);

        if (waitResult == WAIT_OBJECT_0) {
            if (ReadAudioSamples(audioSamples)) {
                float peak = 0.0f;
                for (size_t i = 0; i < DFT_WINDOW_SIZE; ++i) {
                    float a = audioSamples[i] < 0.0f ? -audioSamples[i] : audioSamples[i];
                    if (a > peak) peak = a;
                }
                uint16_t val = static_cast<uint16_t>(peak * 511.0f);
                if (val > 511) val = 511;

                uint16_t debugBins[SPECTROGRAM_HEIGHT];
                for (size_t i = 0; i < SPECTROGRAM_HEIGHT; ++i) {
                    debugBins[i] = val;
                }
                PushSpectrumColumn(debugBins);
            } else {
                PushSpectrumColumn(emptyBins);
            }
            RenderFrame();
        } else if (waitResult == WAIT_TIMEOUT) {
            PushSpectrumColumn(emptyBins);
            RenderFrame();
        }

        MSG msg = {0};
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = false;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    CleanupAudio();
    CleanupGraphics();

    return 0;
}

LRESULT CALLBACK WindowProc(
    HWND hWnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (uMsg) {
        case WM_CREATE: {
            return 0;
        }
        case WM_DESTROY: {
            PostQuitMessage(0);
            return 0;
        }
        case WM_PAINT: {
            RenderFrame();
            ValidateRect(hWnd, NULL);
            return 0;
        }
        case WM_SIZE: {
            ResizeGraphics(LOWORD(lParam), HIWORD(lParam));
            InvalidateRect(hWnd, NULL, FALSE);
            return 0;
        }
        default: {
            break;
        }
    }

    return DefWindowProc(hWnd, uMsg, wParam, lParam);
}
