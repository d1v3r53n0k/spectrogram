cmake_minimum_required(VERSION 3.31)

project(spectrogram LANGUAGES CXX)

add_executable(spectrogram WIN32
    src/main.cpp
    src/graphics.cpp
    src/audio.cpp
    src/dsp.cpp
)

target_include_directories(spectrogram PRIVATE include)

target_link_libraries(spectrogram PRIVATE
    kernel32
    user32
    d2d1
    ole32
)

target_compile_definitions(spectrogram PRIVATE UNICODE _UNICODE)

if(MINGW)
    target_compile_options(spectrogram PRIVATE -municode)
    target_link_options(spectrogram PRIVATE -municode)
endif()
