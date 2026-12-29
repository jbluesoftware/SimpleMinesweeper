cmake_minimum_required(VERSION 3.20)
project(Minesweeper LANGUAGES C CXX)

# ---- C++ language settings --------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---- SDL3 dependencies ------------------------------------------------------

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_image REQUIRED CONFIG)
find_package(SDL3_ttf REQUIRED CONFIG)

# ---- Paths ------------------------------------------------------------------

set(SRC_DIR  "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(CORE_DIR "${SRC_DIR}/core")

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "${CORE_DIR}/*.cpp")
file(GLOB APP_SOURCES CONFIGURE_DEPENDS "${SRC_DIR}/*.cpp")

# ==============================================================================
# CORE LIBRARY
# Game logic and input handling. New .cpp files under src/core are included.
# ==============================================================================

add_library(core STATIC ${CORE_SOURCES})

# Lets any file write #include "core/InputManager.h" from anywhere.
target_include_directories(core PUBLIC ${SRC_DIR})

# core uses SDL (InputManager does), so it must link SDL3.
target_link_libraries(core PUBLIC
    SDL3::SDL3
    SDL3_image::SDL3_image
    SDL3_ttf::SDL3_ttf
)

# ==============================================================================
# APPLICATION EXECUTABLE
# Entry point and top-level code in src/. New .cpp files in src/ are included.
# ==============================================================================

add_executable(minesweeper ${APP_SOURCES})

target_link_libraries(minesweeper PRIVATE core)

# ---- Platform settings ------------------------------------------------------

# Apple Silicon: explicitly target arm64
set_target_properties(minesweeper PROPERTIES
    OSX_ARCHITECTURES "arm64"
)