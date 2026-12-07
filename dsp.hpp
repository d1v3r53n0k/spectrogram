#ifndef DSP_H
#define DSP_H

#include <cstdint>
#include <cstddef>

constexpr size_t DSP_WINDOW_SIZE = 480;
constexpr size_t DSP_BIN_COUNT = 241; // (480 / 2) + 1

void InitDSP();
void ComputeSpectrum(const float* samples, uint16_t* outBins);

#endif /* DSP_H */
