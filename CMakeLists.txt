cmake_minimum_required(VERSION 3.20)
project(Minesweeper LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build SDL3 as a static library so the final binary is self-contained
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON  CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-3.2.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(SDL3)

add_executable(minesweeper
    src/main.cpp
)

target_link_libraries(minesweeper PRIVATE SDL3::SDL3)

# Apple Silicon: explicitly target arm64 (this is the default on your machine)
set_target_properties(minesweeper PROPERTIES
    OSX_ARCHITECTURES "arm64"
)