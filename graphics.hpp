#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <Windows.h>
#include <cstdint>

const UINT SPECTROGRAM_WIDTH = 386;
const UINT SPECTROGRAM_HEIGHT = 241;

bool InitGraphics(HWND hWnd);
void CleanupGraphics();
void ResizeGraphics(UINT width, UINT height);
void RenderFrame();
void PushSpectrumColumn(const uint16_t *bins);

#endif  /* GRAPHICS_H */
