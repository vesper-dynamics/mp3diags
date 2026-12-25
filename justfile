# MP3 Diags (Qt 6 / C++23) task runner

build_dir := "build/release"
debug_dir := "build/debug"

# Show available recipes
default:
    @just --list

# Configure Release build with CMake + Ninja
configure:
    cmake -S . -B {{build_dir}} -G Ninja -DCMAKE_BUILD_TYPE=Release

# Build Release binary and mp3diags_core library
build: configure
    cmake --build {{build_dir}}

# Configure and build Debug binary
build-debug:
    cmake -S . -B {{debug_dir}} -G Ninja -DCMAKE_BUILD_TYPE=Debug
    cmake --build {{debug_dir}}

# Run the standalone mp3diags_core CTest suite
test: build
    ctest --test-dir {{build_dir}} --output-on-failure

# Build and launch MP3 Diags
run *args: build
    ./{{build_dir}}/MP3Diags-unstable {{args}}

# Install binary to prefix (default: /usr/local)
install prefix="/usr/local": build
    cmake --install {{build_dir}} --prefix {{prefix}}

# Remove build artifacts
clean:
    rm -rf build
