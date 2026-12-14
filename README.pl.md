# Warblade

🇬🇧 [English version](README.md)

Mała zręcznościowa strzelanka kosmiczna napisana w C++ z biblioteką [SFML](https://www.sfml-dev.org/).

**To mój pierwszy projekt w C++**, napisany w 2020 roku jako projekt zaliczeniowy na
[Politechnice Wrocławskiej](https://pwr.edu.pl/) (Windows, MinGW). Później przeniosłem go na macOS i Linuksa,
a teraz buduje się na wszystkich trzech systemach przez CMake, który sam pobiera SFML. Kod zostawiłem taki,
jaki napisałem wtedy, z wyjątkiem poprawek potrzebnych do zbudowania i uruchomienia.

![Rozgrywka w Warblade](docs/screenshot.png)

## Pobieranie

Gotowe paczki są na stronie [Releases](../../releases):

| System | Plik | Uruchomienie |
|---|---|---|
| Windows 10/11 (x64) | `Warblade-<wersja>-windows-x64.zip` | rozpakuj, uruchom `bin/WarbladeApp.exe` |
| macOS 11+ (Apple Silicon i Intel) | `Warblade-<wersja>-macos-universal.zip` | rozpakuj, otwórz `Warblade.app` |
| Linux (x86_64) | `Warblade-<wersja>-linux-x86_64.tar.gz` | rozpakuj, uruchom `bin/WarbladeApp` |

- **macOS:** aplikacja nie jest notaryzowana. Przy pierwszym uruchomieniu macOS ją zablokuje; zezwól na nią
  w *Ustawieniach systemowych → Prywatność i ochrona → Otwórz mimo to* albo wpisz
  `xattr -dr com.apple.quarantine Warblade.app`.
- **Windows:** SmartScreen może ostrzec o nieznanym wydawcy: *Więcej informacji → Uruchom mimo to*.
- **Linux:** potrzebne są typowe biblioteki, np. na Debianie/Ubuntu:
  `sudo apt install libopenal1 libflac12 libvorbisfile3 libfreetype6 libxrandr2 libxcursor1 libudev1 libgl1`
  (nazwy pakietów różnią się nieco między wersjami).

## Sterowanie

| Klawisz | Działanie |
|---|---|
| Kliknięcie **Start** | rozpoczęcie gry |
| ← / → | ruch statku |
| Spacja | strzał |
| Esc | powrót / wyjście |

## Budowanie ze źródeł

Wymagania: CMake 3.18+, kompilator C++17 (MSVC, GCC albo Clang) i Git. SFML 2.6.2 pobiera się i buduje
automatycznie przy pierwszej konfiguracji.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Uruchomienie:

| System | Polecenie |
|---|---|
| macOS | `open build/bin/Warblade.app` |
| Linux | `./build/bin/WarbladeApp` |
| Windows | `build\bin\WarbladeApp.exe` |

Na Linuksie najpierw zainstaluj zależności SFML (Debian/Ubuntu):

```bash
sudo apt install libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
  libgl1-mesa-dev libfreetype-dev libopenal-dev libflac-dev libvorbis-dev
```

Paczkę taką jak w Releases zrobisz poleceniem:

```bash
cmake --install build --component game --prefix Warblade
```

Wydania buduje GitHub Actions ([`.github/workflows/build.yml`](.github/workflows/build.yml)) po wypchnięciu
tagu `v*`.

## Licencja

Kod: [MIT](LICENSE) © Roman Nawrot. Czcionka *No Virus* (Khurasan) jest darmowa do użytku prywatnego
i komercyjnego. SFML: licencja zlib/png; wersja na Windows zawiera OpenAL Soft (`openal32.dll`, LGPL).
