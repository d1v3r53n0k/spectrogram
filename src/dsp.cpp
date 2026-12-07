#include "dsp.hpp"
#include <cmath>

constexpr float PI = 3.14159265358979323846f;
constexpr float MIN_DB = -80.0f; // Порог шума (ниже — чёрный цвет 0)
constexpr float MAX_DB = 0.0f;   // Потолок громкости (белый цвет 511)

static float g_window[DSP_WINDOW_SIZE];
static float g_cosTable[DSP_BIN_COUNT][DSP_WINDOW_SIZE];
static float g_sinTable[DSP_BIN_COUNT][DSP_WINDOW_SIZE];

void InitDSP() {
    for (size_t n = 0; n < DSP_WINDOW_SIZE; ++n) {
        // Окно Ханна (убирает "растекание" частот по соседним бинам)
        g_window[n] = 0.5f * (1.0f - std::cos(2.0f * PI * n / (DSP_WINDOW_SIZE - 1)));
    }

    for (size_t k = 0; k < DSP_BIN_COUNT; ++k) {
        for (size_t n = 0; n < DSP_WINDOW_SIZE; ++n) {
            float angle = 2.0f * PI * k * n / DSP_WINDOW_SIZE;
            g_cosTable[k][n] = std::cos(angle);
            g_sinTable[k][n] = -std::sin(angle);
        }
    }
}

void ComputeSpectrum(const float* samples, uint16_t* outBins) {
    float windowed[DSP_WINDOW_SIZE];
    for (size_t n = 0; n < DSP_WINDOW_SIZE; ++n) {
        windowed[n] = samples[n] * g_window[n];
    }

    // Нормировочный коэффициент (учитывает размер окна и ослабление окна Ханна)
    const float norm = 4.0f / static_cast<float>(DSP_WINDOW_SIZE);

    for (size_t k = 0; k < DSP_BIN_COUNT; ++k) {
        float re = 0.0f;
        float im = 0.0f;

        for (size_t n = 0; n < DSP_WINDOW_SIZE; ++n) {
            re += windowed[n] * g_cosTable[k][n];
            im += windowed[n] * g_sinTable[k][n];
        }

        // Амплитуда бина (для DC k=0 и Найквиста k=205 делим на 2)
        float mag = std::sqrt(re * re + im * im) * norm;
        if (k == 0 || k == DSP_BIN_COUNT - 1) {
            mag *= 0.5f;
        }

        // Перевод в децибелы (защита от log10(0))
        float db = 20.0f * std::log10(mag + 1e-7f);

        // Нормализация [MIN_DB .. MAX_DB] -> [0 .. 511]
        float normalized = (db - MIN_DB) / (MAX_DB - MIN_DB);
        if (normalized < 0.0f) normalized = 0.0f;
        if (normalized > 1.0f) normalized = 1.0f;

        outBins[k] = static_cast<uint16_t>(normalized * 511.0f);
    }
}
