#!/usr/bin/env bash
#
# build.sh - Configure and build the Minesweeper project with CMake.
#
# Usage:
#   ./build.sh                 # Debug build (default)
#   ./build.sh release         # Release build
#   ./build.sh run             # Debug build, then run the game
#   ./build.sh release run     # Release build, then run
#   ./build.sh clean           # Delete the build directory
#   ./build.sh reconfigure     # Force a fresh CMake configure

set -euo pipefail

# ---- Settings ---------------------------------------------------------------

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${PROJECT_ROOT}/build"
TARGET_NAME="minesweeper"
BUILD_TYPE="Debug"
RUN_AFTER_BUILD=false
RECONFIGURE=false
CLEAN=false

# ---- Argument parsing -------------------------------------------------------

for arg in "$@"; do
    case "$arg" in
        debug|Debug)       BUILD_TYPE="Debug" ;;
        release|Release)   BUILD_TYPE="Release" ;;
        relwithdebinfo)    BUILD_TYPE="RelWithDebInfo" ;;
        run)               RUN_AFTER_BUILD=true ;;
        reconfigure)       RECONFIGURE=true ;;
        clean)             CLEAN=true ;;
        -h|--help)
            sed -n '3,11p' "${BASH_SOURCE[0]}"
            exit 0
            ;;
        *)
            echo "Unknown argument: $arg" >&2
            echo "Run ./build.sh --help for usage." >&2
            exit 1
            ;;
    esac
done

# ---- Helpers ----------------------------------------------------------------

log() { printf '\033[1;34m==>\033[0m %s\n' "$*"; }
die() { printf '\033[1;31merror:\033[0m %s\n' "$*" >&2; exit 1; }

require() {
    command -v "$1" >/dev/null 2>&1 || die "'$1' not found. $2"
}

# ---- Preflight checks -------------------------------------------------------

require cmake "Install with: brew install cmake"

if [[ "$(uname -s)" == "Darwin" && "$(uname -m)" != "arm64" ]]; then
    echo "warning: not running on Apple Silicon (arch: $(uname -m))" >&2
fi

if [[ "$CLEAN" == true ]]; then
    log "Removing ${BUILD_DIR}"
    rm -rf "$BUILD_DIR"
    exit 0
fi

# ---- Configure --------------------------------------------------------------

GENERATOR_ARGS=()
if command -v ninja >/dev/null 2>&1; then
    GENERATOR_ARGS=(-G Ninja)
fi

# Reconfigure if requested, or if no build directory exists yet
if [[ "$RECONFIGURE" == true || ! -f "${BUILD_DIR}/CMakeCache.txt" ]]; then
    if [[ "$RECONFIGURE" == true ]]; then
        log "Forcing reconfigure (removing CMakeCache.txt)"
        rm -f "${BUILD_DIR}/CMakeCache.txt"
    fi
    log "Configuring (${BUILD_TYPE})"
    cmake -S "$PROJECT_ROOT" -B "$BUILD_DIR" \
        -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
        ${GENERATOR_ARGS[@]+"${GENERATOR_ARGS[@]}"}
else
    # Keep the existing configure, but make sure the build type matches
    CURRENT_TYPE="$(grep -E '^CMAKE_BUILD_TYPE:' "${BUILD_DIR}/CMakeCache.txt" | cut -d= -f2 || true)"
    if [[ "$CURRENT_TYPE" != "$BUILD_TYPE" ]]; then
        log "Build type changed (${CURRENT_TYPE:-none} -> ${BUILD_TYPE}), reconfiguring"
        cmake -S "$PROJECT_ROOT" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
    fi
fi

# ---- Build ------------------------------------------------------------------

log "Building ${TARGET_NAME}"
cmake --build "$BUILD_DIR" --target "$TARGET_NAME" --parallel

# ---- Run --------------------------------------------------------------------

EXECUTABLE="${BUILD_DIR}/${TARGET_NAME}"
if [[ ! -x "$EXECUTABLE" ]]; then
    # Multi-config generators place binaries in a subfolder
    EXECUTABLE="${BUILD_DIR}/${BUILD_TYPE}/${TARGET_NAME}"
fi

if [[ "$RUN_AFTER_BUILD" == true ]]; then
    log "Running ${EXECUTABLE}"
    exec "$EXECUTABLE"
fi

log "Build complete: ${EXECUTABLE}"