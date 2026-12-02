# `std::variant` w C++17: zadania

Pięć [zadań na zajęcia](zadania.md): dwa najprostsze, jedno konkretne i dwa praktyczne.
Zadania są przeznaczone do samodzielnego wykonania, bez pomocy AI.

- [Zadanie 1](zadanie1) (najprostsze): pole formularza. Przewidywanie wyniku i odczyt przez `index`, `holds_alternative`, `get`, `get_if`.
- [Zadanie 2](zadanie2) (najprostsze): gniazdo sesji. `std::monostate`, `emplace`, kopiowanie, `swap` i zmiana wartości przez `get_if`.
- [Zadanie 3](zadanie3) (konkretne): płatności w kasie. `std::visit` na trzy sposoby (struktura, lambda generyczna, `overloaded`) i dopisanie nowej alternatywy.
- [Zadanie 4](zadanie4) (praktyczne): zamówienie w sklepie. Maszyna stanów z dwoma wariantami (stan i zdarzenie).
- [Zadanie 5](zadanie5) (praktyczne): drzewo wyrażeń. Rekurencyjny typ z wariantem i `visit` w rekurencji.

## Wymagania

- kompilator z obsługą **C++17**:
  - Linux: `g++` w wersji 7 lub nowszej albo `clang++` 5 lub nowszy,
  - macOS: `clang++` z Xcode Command Line Tools (`xcode-select --install`),
  - Windows: Visual Studio 2017 (15.7) lub nowsze (Build Tools wystarczą) albo MinGW-w64 / MSYS2 (g++ 7+),
- opcjonalnie **CMake >= 3.10** (jeśli go nie masz, użyj wariantu B niżej).

Zadania nie wymagają żadnych dodatkowych bibliotek, tylko biblioteki standardowej.

## Jak pracować nad zadaniem

1. Przeczytaj treść zadania w [zadania.md](zadania.md).
2. Otwórz `zadanieN/main.cpp`. Na górze jest opis zadania. Dalej plik ma wyraźne części:
   - `NARZĘDZIA TESTOWE` (gotowe, nie zmieniaj),
   - `TWOJE ZADANIE` (tu pracujesz): każda funkcja do uzupełnienia ma ramkę z opisem (`ZADANIE`, `UŻYJ`, `PODPOWIEDŹ`) i oznaczenie `TODO`,
   - `TESTY` (gotowe, nie zmieniaj).
3. W funkcjach do uzupełnienia argumenty mają już nazwy, a pod nimi stoi `(void)nazwa;`. Chroni to przed ostrzeżeniem o nieużywanym argumencie, zanim zaczniesz go używać. Gdy użyjesz argumentu, tę linię możesz usunąć.
4. Skompiluj i uruchom program. Każda linia `[OK]` to zaliczony test, a `[BLAD]` to coś do poprawienia.
5. Zadanie jest skończone, gdy na końcu pojawi się `Wszystko OK.` (kod wyjścia programu to wtedy `0`).

Nie zmieniaj kodu testów, oprócz odpowiedzi `"???"` w zadaniach 1 i 2.

Na starcie każdy program się kompiluje i wypisuje `[BLAD]`. Tak ma być: funkcje do uzupełnienia zwracają na razie wartości zastępcze.

## Budowanie: wariant A, CMake (Linux, macOS, Windows)

W katalogu głównym projektu (na przykładzie `zadanie1`):

```
cmake -S zadanie1 -B zadanie1/build
cmake --build zadanie1/build
```

Uruchomienie na **Linux / macOS**:

```
./zadanie1/build/program
```

Uruchomienie na **Windowsie** (PowerShell, Visual Studio):

```
.\zadanie1\build\Debug\program.exe
```

Jeśli na Windowsie używasz MinGW (`cmake -S zadanie1 -B zadanie1/build -G "MinGW Makefiles"`), program leży bez katalogu `Debug`:

```
.\zadanie1\build\program.exe
```

Po zmianie `main.cpp` wystarczy ponownie wykonać `cmake --build zadanie1/build` i uruchomić program.

## Budowanie: wariant B, bez CMake

Wejdź do katalogu zadania (np. `cd zadanie1`) i wykonaj:

| System | Kompilacja | Uruchomienie |
| --- | --- | --- |
| Linux | `g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o program` | `./program` |
| macOS | `clang++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o program` | `./program` |
| Windows, MinGW / MSYS2 | `g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o program.exe` | `.\program.exe` |
| Windows, Visual Studio | `cl /EHsc /std:c++17 /utf-8 /W4 main.cpp /Fe:program.exe` | `.\program.exe` |

Dla Visual Studio użyj okna **Developer PowerShell for VS** (lub *Developer Command Prompt*), bo zwykły terminal nie zna polecenia `cl`.

## Najczęstsze problemy

- `cmake: command not found`: użyj wariantu B albo zainstaluj CMake.
- Błąd o `-std=c++17` lub o nieznanym standardzie, albo brak pliku `<variant>`: kompilator jest zbyt stary. Zaktualizuj go.
- Na Windowsie nie ma `build\Debug\program.exe`: sprawdź, czy nie ma `build\program.exe` (MinGW) albo `build\Release\program.exe`.
- Polskie litery w komentarzach wyglądają dziwnie: plik jest zapisany w UTF-8. Ustaw w edytorze kodowanie UTF-8. Na działanie programu to nie wpływa.
- Bardzo długi komunikat błędu przy `std::visit`: szukaj pierwszej linii z `error:` oraz linii `required from here`, która wskazuje na Twój kod.
