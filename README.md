# MP3 Diags (Updated Qt 6 / C++23 Fork)

I used MP3 Diags for many, many years and simply wanted an updated version that builds cleanly on modern Linux systems without the extra clutter.

This is an independent fork focused on MP3 Diags's core strength: scanning the binary structure of MP3 files (audio frames, VBR headers, null/unknown streams, truncated frames, and tag containers) and safely repairing structural issues.

> **Disclaimer:** I have not had any contact with—nor have I tried to contact—the original author(s) of MP3 Diags. This is simply a new version with features removed that I thought didn't belong in the tool, updated for modern C++ and Qt 6. My only goal is to make the tool available for people who want it, and that's it.

## What changed in this fork

- **Removed unrelated features:** Stripped out the built-in tag editor, file renamer, MusicBrainz/Discogs album-info downloaders, and legacy Windows/qmake build scripts. (Read-only tag and cover art inspection remains intact.)
- **Modernized to C++23:** Upgraded from C++11 to C++23, replaced removed `std::auto_ptr` usage with `std::unique_ptr`, and switched CMake to modern Boost imported targets.
- **Ported to Qt 6:** Migrated from Qt 5 to Qt 6 (`Qt6::Widgets`, `Qt6::Xml`, `Qt6::Network`, `Qt6::LinguistTools`, and `Qt6::Core5Compat` for legacy ID3v1 character encodings), including replacing `QDirModel` with `QFileSystemModel` and `QDesktopWidget` with `QScreen`.
- **Separated `mp3diags_core` library:** Split the MP3 scanner, stream parsers, diagnostics, and repair transforms into a standalone static library target (`mp3diags::core`) with zero `Qt6::Widgets` dependency, verified by a headless CTest smoke test (`ctest`).

## Building from source (Linux)

### Dependencies

- C++23 compiler (GCC / Clang)
- CMake 3.16+ and Ninja (or Make)
- Qt 6 (`Widgets`, `Xml`, `Network`, `LinguistTools`, `Core5Compat`)
- Boost (`program_options`, `serialization`)
- zlib

On Arch / CachyOS:

```sh
sudo pacman -S cmake ninja qt6-base qt6-tools qt6-5compat boost zlib
```

### Compile and run

With [`just`](https://github.com/casey/just):

```sh
just build
just test
just run
```

Or directly with CMake + Ninja:

```sh
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
ctest --test-dir build/release --output-on-failure
./build/release/MP3Diags-unstable
```

## License

Licensed under the **GNU General Public License v2** (see [COPYING](COPYING)), matching the original project.

---

## Original project (not associated with this fork)

The links below are for the original MP3 Diags project by Marian Ciobanu. **They are not associated with this fork or with us in any way:**

- Original GitHub repository: https://github.com/mciobanu/mp3diags
- Original website: https://mp3diags.sf.net/unstable
- Original blog: https://mp3diags.blogspot.com/
