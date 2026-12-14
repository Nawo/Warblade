# Changelog

Wszystkie znaczące zmiany w tym projekcie będą dokumentowane w tym pliku.

## [1.0.0] - 2026-12-14
Pierwsze wydanie z gotowymi paczkami dla Windows, macOS i Linuksa.

### Dodano
- GitHub Actions: build na Windows (MSVC), macOS (uniwersalny arm64 + x86_64) i Linux; po tagu `v*` paczki
  trafiają do wydania na GitHubie.
- Paczka `Warblade.app` na macOS z zasobami w `Contents/Resources` i frameworkami SFML (OpenAL, FLAC, Vorbis,
  FreeType) w `Contents/Frameworks`.
- `LICENSE` (MIT), angielski `README.md` i polski `README.pl.md`.

### Zmieniono
- SFML przypięty do wersji 2.6.2 (wcześniej ruchoma gałąź `2.6.x`) i linkowany statycznie.
- Gra szuka zasobów względem pliku wykonywalnego, więc działa niezależnie od katalogu, z którego ją uruchomiono
  (`bin/` obok `Textures/`, `Sounds/`, `Fonts/`; na macOS `Contents/Resources`).
- Na Windows gra nie otwiera okna konsoli; `openal32.dll` jest kopiowany obok pliku `.exe`.
- Usunięto z repozytorium nieużywane biblioteki i nagłówki SFML dla MinGW (`include/`, `lib/`).

### Naprawiono
- Niezainicjalizowana flaga `next` w `State`: menu główne mogło zostać pominięte przy starcie.

## Port na macOS (2026-07)
### Zmieniono
- Portowanie gry na macOS:
  - Zastąpiono stare biblioteki SFML dla MinGW mechanizmem `FetchContent` w CMake, aby biblioteka SFML pobierała się i budowała automatycznie z GitHuba podczas kompilacji.
  - Usunięto odniesienie do `#include <windows.h>` z `src/State.h`, które blokowało budowanie projektu na systemach uniksowych.
  - Dodano komendę CMake `file(COPY ...)` kopiującą zasoby gry (tekstury, dźwięki, czcionki) do katalogu budowania.
  - Usunięto windowsową komendę `system("pause")` z `src/Player.cpp`.
  - Naprawiono problem z niedziałającą klawiaturą na macOS (błąd "We got a keyboard without any keys") implementując własny menedżer wejścia bazujący na buforowaniu zdarzeń `sf::Event` zamiast wadliwego `sf::Keyboard::isKeyPressed`.
  - Naprawiono problem z jednorazowym strzelaniem wynikający ze specyficznego działania funkcji `std::chrono::time_since_epoch().count()`. Zamieniono to na prosty mechanizm `sf::Clock` odliczający milisekundy od włączenia gry, uodparniając kod na przepełnienie typu `int`. Zadbano też o inicjalizację zmiennych logicznych gracza w `Player.cpp`.
  - Zmieniono przycisk strzelania z `LControl` na `Spację`, by ominąć systemowe ograniczenia macOS powodujące blokowanie ruchu statku, gdy wciśnięty był klawisz modyfikatora.
  - Dodano plik `.gitignore`, usunięto z repozytorium pliki w `build/` oraz pliki systemowe.
  - Dodano `README.md` z opisem projektu, historią (PWr 2020) oraz dokładną instrukcją instalacji.
