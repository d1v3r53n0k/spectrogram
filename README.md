# Audio Spectrogram

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C)
![Windows](https://img.shields.io/badge/Platform-Windows-0078D6)

Приложение под Windows для визуализации частотного спектра звука системы в реальном времени.

https://github.com/user-attachments/assets/b396b51b-e56b-40cf-a50a-19d2407af583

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
