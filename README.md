# Audio Spectrogram

Приложение под Windows для визуализации частотного спектра звука системы в реальном времени.

<video controls src="https://github.com/d1v3r53n0k/spectrogram/blob/main/docs/demo.mp4?raw=true" title="Demo"></video>

## Основные возможности

+ Захват системного звука с помощью `WASAPI` Loopback
+ Спектральный анализ средствами `DFT`
+ Плавная отрисовка спектрограммы с частотой до 60 FPS благодаря `Direct2D`

## Стек технологий

+ **Язык**: C++
+ **Аудио**: WASAPI
+ **Графика**: WinAPI & Direct2D
+ **Сборка**: CMake

## Инструкция по сборке

1. **Клонируйте репозиторий**

```cmd
git clone https://github.com/d1v3r53n0k/spectrogram.git
cd spectrogram
```

2. **Соберите проект через CMake**

* Visual Studio (MSVC)
```cmd
cmake -B build -G "NMake Makefiles"
cmake --build build --config Release
```

* MinGW (GCC)
```cmd
cmake -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

3. **Запустите приложение**

```cmd
.\build\spectrogram.exe
```
