# Warblade

🇵🇱 [Wersja polska](README.pl.md)

A small arcade space shooter written in C++ with [SFML](https://www.sfml-dev.org/).

**This was my first C++ project**, written in 2020 as a course project at the
[Wrocław University of Science and Technology](https://pwr.edu.pl/en/) (Windows, MinGW).
It was later ported to macOS/Linux and now builds on all three systems with CMake, which downloads SFML
automatically. The code is kept as it was written back then, apart from fixes needed to build and run it.

![Warblade gameplay](docs/screenshot.png)

## Download

Ready-to-play builds are on the [Releases](../../releases) page:

| System | File | How to run |
|---|---|---|
| Windows 10/11 (x64) | `Warblade-<version>-windows-x64.zip` | unzip, run `bin/WarbladeApp.exe` |
| macOS 11+ (Apple Silicon and Intel) | `Warblade-<version>-macos-universal.zip` | unzip, open `Warblade.app` |
| Linux (x86_64) | `Warblade-<version>-linux-x86_64.tar.gz` | unpack, run `bin/WarbladeApp` |

- **macOS:** the app is not notarized. On the first launch macOS blocks it; allow it in
  *System Settings → Privacy & Security → Open Anyway*, or run
  `xattr -dr com.apple.quarantine Warblade.app`.
- **Windows:** SmartScreen may warn about an unknown publisher: *More info → Run anyway*.
- **Linux:** needs the usual runtime libraries, e.g. on Debian/Ubuntu:
  `sudo apt install libopenal1 libflac12 libvorbisfile3 libfreetype6 libxrandr2 libxcursor1 libudev1 libgl1`
  (package names differ slightly between releases).

## Controls

| Key | Action |
|---|---|
| Mouse click on **Start** | start the game |
| ← / → | move the ship |
| Space | shoot |
| Esc | back / quit |

## Building from source

Requirements: CMake 3.18+, a C++17 compiler (MSVC, GCC or Clang) and Git. SFML 2.6.2 is downloaded and built
automatically on the first configure.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Run the game:

| System | Command |
|---|---|
| macOS | `open build/bin/Warblade.app` |
| Linux | `./build/bin/WarbladeApp` |
| Windows | `build\bin\WarbladeApp.exe` |

On Linux, install SFML's build dependencies first (Debian/Ubuntu):

```bash
sudo apt install libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
  libgl1-mesa-dev libfreetype-dev libopenal-dev libflac-dev libvorbis-dev
```

A release package (the same layout as on the Releases page) can be made with:

```bash
cmake --install build --component game --prefix Warblade
```

Releases are built by GitHub Actions ([`.github/workflows/build.yml`](.github/workflows/build.yml)) when a
`v*` tag is pushed.

## Project layout

```
src/        game code: states (main menu, game), player, enemies, bullets, GUI, sound
Textures/   sprites and backgrounds
Sounds/     music and sound effects
Fonts/      "No Virus" font
docs/       screenshot
```

## Credits and license

- Code: [MIT](LICENSE) © Roman Nawrot.
- Font *No Virus* by Khurasan, free for personal and commercial use (see [`Fonts/More Info.txt`](Fonts/More%20Info.txt)).
- [SFML](https://www.sfml-dev.org/) is distributed under the zlib/png license; the Windows build ships
  OpenAL Soft (`openal32.dll`, LGPL).
