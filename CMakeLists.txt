cmake_minimum_required(VERSION 3.16)
project(BioBuster LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(BioBuster WIN32
    src/main.cpp
    src/Renderer.cpp
    src/Audio.cpp
    src/Sprites.cpp
    src/Level.cpp
    src/Entities.cpp
    src/Game.cpp
)

target_link_libraries(BioBuster PRIVATE user32 gdi32 winmm)
