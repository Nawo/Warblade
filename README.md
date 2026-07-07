# Warblade Game

Gra napisana w języku C++ z wykorzystaniem biblioteki **SFML**. 

Początkowo był to mój pierwszy większy projekt programistyczny – **projekt zaliczeniowy zrealizowany na Politechnice Wrocławskiej w 2020 roku**. Został on później zaktualizowany i przeportowany na systemy UNIX-owe (macOS/Linux), m.in. implementując pobieranie zależności poprzez narzędzia CMake (FetchContent) oraz poprawiając działanie klawiatury i systemowe ograniczenia.

## Wymagania

- **CMake** (minimum 3.18)
- Kompilator **C++** obsługujący C++14/17 (np. GCC, Clang)
- Git (do automatycznego pobrania SFML)

Biblioteka SFML nie musi być wcześniej zainstalowana w systemie. Narzędzie CMake pobierze ją i skompiluje jej niezbędne moduły całkowicie automatycznie podczas pierwszego budowania.

## Budowanie i Uruchamianie

1. Pobierz lub sklonuj repozytorium na swój komputer.
2. Otwórz terminal w głównym katalogu projektu.
3. Utwórz folder `build` i przejdź do niego:
   ```bash
   mkdir build
   cd build
   ```
4. Wygeneruj pliki budowania za pomocą CMake:
   ```bash
   cmake ..
   ```
5. Skompiluj projekt (dodaj parametr `-j8` lub `-j4` do kompilacji wielowątkowej, by przyspieszyć proces):
   ```bash
   make -j8
   ```
6. Po udanej kompilacji, gra wraz z wszystkimi zasobami znajdzie się wewnątrz folderu budowania. Przejdź do folderu z plikiem wykonywalnym i uruchom grę:
   ```bash
   cd src
   ./WarbladeApp
   ```

## Sterowanie

- **Strzałki (Lewo / Prawo)** - poruszanie się statkiem
- **Spacja** - strzelanie
- **Escape** - wyjście z gry
