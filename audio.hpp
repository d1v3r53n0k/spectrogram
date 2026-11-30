#ifndef AUDIO_H
#define AUDIO_H

#include <Windows.h>
#include <cstddef>

const size_t DFT_WINDOW_SIZE = 410;

bool InitAudio();
void CleanupAudio();
HANDLE GetAudioEventHandle();
bool ReadAudioSamples(float *outSamples);

#endif /* AUDIO_H */
