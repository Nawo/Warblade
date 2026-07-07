# Changelog

Wszystkie znaczące zmiany w tym projekcie będą dokumentowane w tym pliku.

## [Unreleased]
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
