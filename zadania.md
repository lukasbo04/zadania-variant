# `std::variant` (C++17): zadania

Pięć zadań na zajęcia: dwa najprostsze, jedno konkretne i dwa praktyczne.
Każde zadanie ma katalog `zadanieN/` z gotowym `main.cpp` (testy są napisane, Ty uzupełniasz miejsca oznaczone `TODO`) i `CMakeLists.txt`.
Program kończy się komunikatem `Wszystko OK.`, gdy wszystko jest poprawne.

| Nr | Poziom | Temat | Katalog | Mechanizmy |
| --- | --- | --- | --- | --- |
| 1 | najprostsze | pole formularza: przewidywanie i odczyt wartości | `zadanie1` | `index`, `holds_alternative`, `get`, `get_if`, `bad_variant_access`, porównywanie wariantów |
| 2 | najprostsze | gniazdo sesji: `std::monostate` i `emplace` | `zadanie2` | `monostate`, `emplace`, kopiowanie i `swap`, zmiana wartości przez `get_if` |
| 3 | konkretne | płatności w kasie: `std::visit` na trzy sposoby | `zadanie3` | wizytor jako struktura, lambda generyczna, `overloaded`, dopisanie nowej alternatywy |
| 4 | praktyczne | zamówienie w sklepie: maszyna stanów | `zadanie4` | dwa warianty (stan i zdarzenie), `visit` + `get_if`, `index`, `holds_alternative` |
| 5 | praktyczne | drzewo wyrażeń | `zadanie5` | rekurencyjny typ z wariantem, `visit` w rekurencji, budowanie nowego drzewa |

## Jak pracować

1. Otwórz `zadanieN/main.cpp`. Na górze pliku jest opis zadania. Funkcje do uzupełnienia są oznaczone ramkami z napisami `ZADANIE`, `UŻYJ` i `PODPOWIEDŹ`, a w ich środku stoi `TODO`.
2. W każdej funkcji do uzupełnienia argumenty mają już nazwy, a pod nimi stoi linia `(void)nazwa;`. Chroni ona przed ostrzeżeniem o nieużywanym argumencie, zanim zaczniesz go używać. Gdy użyjesz argumentu, tę linię możesz usunąć.
3. Skompiluj i uruchom program. Każda linia `[OK]` to zaliczony test, a `[BLAD]` to coś do poprawienia. Na starcie każdy program się kompiluje i wypisuje `[BLAD]`, bo funkcje zwracają jeszcze wartości zastępcze.
4. Zadanie jest skończone, gdy na końcu pojawi się `Wszystko OK.` (kod wyjścia programu to wtedy `0`).

Część pliku od nagłówka `TESTY` do końca oraz sekcja `NARZĘDZIA TESTOWE` są gotowe i nie wolno ich zmieniać (jedyny wyjątek to odpowiedzi `"???"` w zadaniach 1 i 2).

### Warunki zaliczenia (dla każdego zadania)

1. Program kompiluje się w standardzie C++17 bez ostrzeżeń przy `-Wall -Wextra`.
2. Program kończy się komunikatem `Wszystko OK.` (kod wyjścia `0`).
3. Kod testów jest niezmieniony, poza miejscami, które zadanie wprost wskazuje.
4. Rozwiązanie używa mechanizmów wskazanych w poleceniu. Testy nie sprawdzą, czy np. użyłeś `std::get_if`, ale to jest celem zadania.

## Jak kompilować i uruchamiać

Zadania wymagają **C++17**: GCC ≥ 7, Clang ≥ 5 albo Visual Studio 2017 (15.7) lub nowsze. Pełna instrukcja i rozwiązywanie problemów: [README.md](README.md).

**Bez CMake** (w katalogu zadania, np. `cd zadanie1`):

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o program
./program
```

Na macOS użyj `clang++` zamiast `g++`. Na Windowsie z MinGW/MSYS2 wynik to `program.exe`. W Visual Studio (Developer Command Prompt):

```
cl /EHsc /std:c++17 /utf-8 /W4 main.cpp /Fe:program.exe
```

**CMake** (w katalogu głównym projektu, na przykładzie `zadanie1`):

```bash
cmake -S zadanie1 -B zadanie1/build
cmake --build zadanie1/build
./zadanie1/build/program
```

---

## Zadanie 1: pole formularza (najprostsze)

Pole formularza może zawierać tekst, liczbę całkowitą albo liczbę rzeczywistą:

```cpp
using Pole = std::variant<std::string, int, double>;   // alternatywy 0, 1, 2
```

**Do zrobienia w `zadanie1/main.cpp`:**

**Część A: przewidywanie.** W funkcji `main` jest dziesięć wierszy, w których zamiast odpowiedzi stoi `"???"`. **Zanim skompilujesz program**, wpisz w każde miejsce swoją odpowiedź: numer aktywnej alternatywy (`0`, `1` albo `2`) albo `true` / `false`. Dopiero potem kompiluj i uruchom. Sprawdź, które przewidywania się nie sprawdziły, i wyjaśnij sobie dlaczego.

> Podpowiedź: przypomnij sobie reguły: która alternatywa jest aktywna po domyślnym utworzeniu wariantu, jak przypisanie wartości wybiera alternatywę, jak porównuje się dwa warianty o RÓŻNYCH aktywnych alternatywach i co zwraca `std::get_if`, gdy żądany typ nie jest aktywny.

**Część B: odczyt wartości.** Uzupełnij cztery funkcje:

| Funkcja | Wynik | Użyj |
| --- | --- | --- |
| `rodzaj(const Pole& p)` | `std::string`: `"tekst"`, `"calkowita"` albo `"rzeczywista"` zależnie od aktywnej alternatywy | `p.index()` |
| `czy_liczba(const Pole& p)` | `bool`: `true`, gdy w polu jest `int` albo `double` | `std::holds_alternative` |
| `calkowita_lub(const Pole& p, int domyslna)` | `int`: liczba z pola, a gdy aktywna jest inna alternatywa, wartość `domyslna` | `std::get_if` (bez wyjątków) |
| `tekst_lub_brak(const Pole& p)` | `std::string`: tekst z pola, a gdy aktywna jest inna alternatywa, `"(brak tekstu)"` | `std::get<std::string>` oraz `try` / `catch` |

**Podpowiedzi:**

- `p.index()` zwraca numer aktywnej alternatywy liczony od 0, w kolejności z listy w `std::variant<...>`. Wystarczy `switch` albo kilka `if`.
- `std::holds_alternative<T>(wariant)` zwraca `bool`, a typ `T` podajesz jawnie w nawiasach `<>`. W `czy_liczba` potrzebujesz dwóch takich pytań połączonych operatorem `||`.
- `std::get_if<T>(&wariant)` przyjmuje **adres** wariantu i zwraca wskaźnik do wartości albo `nullptr`, gdy `T` nie jest aktywny. Dla `const Pole&` wskaźnik ma typ `const int*`. Najpierw sprawdź wskaźnik w `if`, potem odczytaj `*wskaźnik`. Liczba `0` jest poprawną liczbą całkowitą, więc nie myl jej z „brakiem”.
- `std::get<T>(wariant)` zwraca referencję do wartości, a gdy `T` nie jest aktywny, rzuca `std::bad_variant_access`. Złap go przez referencję do `const`: `catch (const std::bad_variant_access&) { ... }`.
- Domyślnie utworzone `Pole` zawiera **pusty tekst** (alternatywa 0), więc `tekst_lub_brak(Pole{})` ma zwrócić `""`, a nie `"(brak tekstu)"`.

**Wymagania:** każda funkcja używa mechanizmu wskazanego w tabeli.

---

## Zadanie 2: gniazdo sesji (najprostsze)

Aplikacja trzyma w jednym „gnieździe” informację, czy ktoś jest zalogowany. `Sesja` nie ma konstruktora domyślnego, więc gniazdo zaczyna jako `std::monostate`, czyli „pusta” alternatywa:

```cpp
struct Sesja {
    explicit Sesja(std::string u);   // brak konstruktora domyślnego
    std::string uzytkownik;
};
using Gniazdo = std::variant<std::monostate, Sesja>;   // alternatywy 0, 1
```

**Do zrobienia w `zadanie2/main.cpp`:**

**Część A: przewidywanie.** W funkcji `main` jest siedem wierszy z `"???"`. **Zanim skompilujesz program**, wpisz w każde miejsce odpowiedź: numer aktywnej alternatywy (`0` albo `1`), `true` / `false` albo nazwę użytkownika (sam tekst, bez cudzysłowów). Potem uruchom program i sprawdź swoje przewidywania.

> Podpowiedź: przypomnij sobie reguły: która alternatywa jest aktywna po domyślnym utworzeniu wariantu, czy kopia wariantu współdzieli wartość z oryginałem, czy ma własną, oraz co robi `swap` dla dwóch wariantów.

**Część B: funkcje.** Uzupełnij pięć funkcji:

| Funkcja | Co robi | Użyj |
| --- | --- | --- |
| `zaloguj(Gniazdo& g, const std::string& uzytkownik)` | zapisuje w gnieździe nową `Sesję` użytkownika; jeśli ktoś był już zalogowany, jego sesja zostaje zastąpiona | `g.emplace<Sesja>(...)` |
| `wyloguj(Gniazdo& g)` | gniazdo wraca do stanu „nikt nie jest zalogowany” | przypisanie `std::monostate{}` |
| `czy_zalogowany(const Gniazdo& g)` | `true`, gdy w gnieździe jest `Sesja` | `std::holds_alternative` |
| `kto(const Gniazdo& g)` | nazwa zalogowanego użytkownika albo `"nikt"` | `std::get_if` |
| `zmien_uzytkownika(Gniazdo& g, const std::string& nowa)` | jeśli ktoś jest zalogowany, zmienia nazwę użytkownika w **istniejącej** sesji na `nowa` i zwraca `true`; w przeciwnym razie nic nie zmienia (gniazdo ma zostać puste, nie tworzysz nowej sesji) i zwraca `false` | `std::get_if` |

**Podpowiedzi:**

- `wariant.emplace<T>(argumenty...)` niszczy dotychczasową wartość i tworzy w wariancie nowy obiekt typu `T`, przekazując argumenty do jego konstruktora. Tutaj argumentem jest nazwa użytkownika.
- Do wariantu można przypisać wartość jednej z jego alternatyw. Pusta alternatywa to `std::monostate{}`.
- `std::get_if<Sesja>(&g)` zwraca wskaźnik do sesji albo `nullptr`. Pole odczytasz przez wskaźnik: `wskaznik->uzytkownik`.
- Dla **nie-const** wariantu `get_if` zwraca zwykły (nie-const) wskaźnik, przez który można zmienić wartość w wariancie na miejscu: `wskaznik->uzytkownik = ...;`. Na tym polega `zmien_uzytkownika`.

**Wymagania:** każda funkcja używa mechanizmu wskazanego w tabeli.

---

## Zadanie 3: płatności w kasie (konkretne)

Kasa przyjmuje płatności trzech rodzajów. Każdy rodzaj to osobna struktura (kwoty w pełnych złotych):

```cpp
struct Gotowka { int kwota; };
struct Karta   { int kwota; std::string koncowka; };   // 4 ostatnie cyfry karty
struct Przelew { int kwota; std::string konto; };      // np. "PL12"
using Platnosc = std::variant<Gotowka, Karta, Przelew>;
```

W pliku jest też gotowy idiom `overloaded`, który skleja kilka lambd w jeden wizytor (od C++20 deklaracja pod nim jest zbędna, w C++17 jest potrzebna).

**Do zrobienia w `zadanie3/main.cpp`:**

**Część A: wizytor jako struktura.** Uzupełnij trzy `operator()` w strukturze `Opis` oraz funkcję `opis(const Platnosc&)`, która wywołuje `std::visit` z `Opis{}`. Opis płatności (kwoty zamieniaj na tekst przez `std::to_string`):

| Rodzaj | Wynik dla kwoty 50 zł |
| --- | --- |
| `Gotowka` | `"gotowka: 50 zl"` |
| `Karta` z końcówką `1234` | `"karta ****1234: 50 zl"` |
| `Przelew` z kontem `PL12` | `"przelew z konta PL12: 50 zl"` |

> Podpowiedzi: `std::visit(wizytor, wariant)` wywołuje ten `operator()` wizytora, którego parametr pasuje do aktywnej alternatywy. Wszystkie `operator()` muszą zwracać ten sam typ (`std::string`). Teksty łącz operatorem `+`. Dodawanie działa od lewej, więc przy pierwszym `+` jedna ze stron musi być `std::string` (np. wynik `std::to_string` albo pole struktury). Dwóch literałów (`"a" + "b"`) nie da się dodać.

**Część B: lambda generyczna.** Funkcja `kwota(const Platnosc&)` zwraca kwotę płatności. Wszystkie rodzaje mają pole `kwota`, więc wystarczy jedna lambda `[](const auto& x) { ... }`.

> Podpowiedź: lambda z parametrem `const auto&` jest szablonem. Kompilator tworzy jej osobną wersję dla każdej alternatywy wariantu. W każdej wersji `x` ma inny typ, ale wszystkie mają pole `kwota`.

**Część C: zestaw lambd.** Funkcja `prowizja(const Platnosc&)` zwraca prowizję kasy w pełnych złotych (dzielenie całkowite). Użyj `std::visit` z `overloaded{...}`, po jednej lambdzie na rodzaj:

| Rodzaj | Prowizja |
| --- | --- |
| `Gotowka` | `0` |
| `Karta` | 2% kwoty, czyli `kwota * 2 / 100` |
| `Przelew` | `1` (stała, niezależnie od kwoty) |

> Podpowiedzi: szkielet wywołania to `std::visit(overloaded{ lambda1, lambda2, lambda3 }, p)`, gdzie każda lambda ma parametr typu jednego rodzaju płatności, np. `[](const Karta& k) { ... }`. Wszystkie lambdy muszą zwracać ten sam typ (`int`). Parametr, którego nie używasz, możesz zostawić bez nazwy.

**Część D: nowy rodzaj płatności.** W pliku jest już zdefiniowana struktura `struct Blik { int kwota; int kod; };`, ale nie należy ona jeszcze do `Platnosc`.

1. Dopisz `Blik` jako czwartą alternatywę, na końcu listy `Platnosc`.
2. Skompiluj program. Kompilacja ma się zatrzymać w funkcjach, które nie umieją obsłużyć `Blika`. Zobacz, które to funkcje, a które skompilowały się bez zmian.
3. Uzupełnij brakujące obsługi: `opis` dla `Blika` daje `"blik: 50 zl"`, a `prowizja` dla `Blika` to 1% kwoty, czyli `kwota / 100`.
4. Odkomentuj linię `// #define WLACZ_BLIK` (w komentarzu przy części D), żeby włączyć testy `Blika`. Dopóki jej nie odkomentujesz, program nie wypisze `Wszystko OK.`

> Podpowiedzi: komunikaty błędów szablonów są długie. Szukaj pierwszej linii z `error:` oraz linii `required from here`, która wskazuje na Twój kod (funkcję, w której jest `std::visit`). W strukturze `Opis` dopisz czwarty `operator()` dla `Blik`, a w `prowizja` czwartą lambdę.

**Wymagania:** część A używa wizytora w postaci struktury, część B jednej lambdy generycznej, część C `overloaded`. Część D wykonujesz przez dopisanie `Blik` do wariantu (nie przez zmianę testów).

---

## Zadanie 4: zamówienie w sklepie internetowym (praktyczne)

Zamówienie przechodzi przez stany: nowe, opłacone, wysłane, dostarczone albo anulowane. Każdy stan to osobna struktura, która trzyma tylko te dane, które mają w nim sens (numer przesyłki istnieje dopiero w stanie wysłanym). Zmiany stanu wywołują zdarzenia. Stany i zdarzenia to dwa osobne warianty:

```cpp
struct Nowe        { std::string klient; int do_zaplaty; };   // kwota w pełnych złotych
struct Oplacone    { std::string klient; };
struct Wyslane     { std::string klient; std::string przesylka; };
struct Dostarczone { std::string klient; };
struct Anulowane   { std::string powod; };
using Stan = std::variant<Nowe, Oplacone, Wyslane, Dostarczone, Anulowane>;

struct Wplata     { int kwota; };
struct Wysylka    { std::string numer; };
struct Odbior     {};
struct Anulowanie { std::string powod; };
using Zdarzenie = std::variant<Wplata, Wysylka, Odbior, Anulowanie>;
```

**Do zrobienia w `zadanie4/main.cpp`:**

**a) `Stan obsluz(const Stan& stan, const Zdarzenie& zdarzenie)`** zwraca nowy stan po jednym zdarzeniu. Reguły:

| Stan | Zdarzenie | Nowy stan |
| --- | --- | --- |
| `Nowe` | `Wplata` z kwotą równą `do_zaplaty` | `Oplacone` (ten sam klient) |
| `Nowe` | `Anulowanie` | `Anulowane` (powód ze zdarzenia) |
| `Oplacone` | `Wysylka` | `Wyslane` (ten sam klient, numer ze zdarzenia) |
| `Oplacone` | `Anulowanie` | `Anulowane` (powód ze zdarzenia) |
| `Wyslane` | `Odbior` | `Dostarczone` (ten sam klient) |

Każda para stan + zdarzenie, której nie ma w tabeli, nie zmienia stanu: funkcja zwraca ten sam stan razem z jego danymi. W szczególności wpłata o innej kwocie niż `do_zaplaty` jest ignorowana, wysłanego zamówienia nie można anulować, a `Dostarczone` i `Anulowane` to stany końcowe.

> Podpowiedzi:
> 1. Użyj `std::visit` po **stanie**, z osobną lambdą na każdy z pięciu stanów (także końcowych), sklejonymi przez `overloaded`: `std::visit(overloaded{ [&](const Nowe& s) -> Stan { ... }, ... }, stan)`.
> 2. `[&]` pozwala lambdzie użyć parametru `zdarzenie`.
> 3. Rodzaj zdarzenia sprawdzasz w środku lambdy: `if (const Wplata* w = std::get_if<Wplata>(&zdarzenie)) { /* tu wolno użyć w->kwota */ }`.
> 4. Lambdy zwracają różne typy (`Oplacone`, `Anulowane`, `Nowe`...), więc każda potrzebuje jawnego `-> Stan`.
> 5. „Bez zmiany” oznacza po prostu `return s;`.

**b) `std::string opis(const Stan& stan)`:**

| Stan | Wynik |
| --- | --- |
| `Nowe` | `"nowe, do zaplaty 120 zl"` |
| `Oplacone` | `"oplacone"` |
| `Wyslane` | `"wyslane, przesylka PL123"` |
| `Dostarczone` | `"dostarczone"` |
| `Anulowane` | `"anulowane: brak towaru"` |

> Podpowiedzi: wszystkie gałęzie `std::visit` muszą zwracać ten sam typ, `std::string`. Sam literał `"oplacone"` ma typ `const char*`, więc w lambdach bez składania tekstu napisz `std::string("oplacone")`. Liczbę zamienisz na tekst przez `std::to_string`.

**c) `bool czy_koncowy(const Stan& stan)`** zwraca `true` dla `Dostarczone` i `Anulowane`. Użyj `std::holds_alternative`.

> Podpowiedź: dwa wywołania `std::holds_alternative<T>(stan)` połączone operatorem `||`.

**d) `Stan przetworz(Stan stan, const std::vector<Zdarzenie>& zdarzenia, std::vector<std::string>& dziennik)`** obsługuje zdarzenia po kolei, zaczynając od podanego stanu, i zwraca stan końcowy. Za każdym razem, gdy zdarzenie **zmienia rodzaj stanu** (porównaj `index()` przed i po), dopisz na końcu `dziennika` wiersz `opis(stary) + " -> " + opis(nowy)`. Zdarzenia zignorowane nie trafiają do dziennika. Wiersze już obecne w `dzienniku` zostają nietknięte.

> Podpowiedź: pętla po zdarzeniach (`for (const Zdarzenie& z : zdarzenia)`). W każdym obrocie: (1) policz nowy stan przez `obsluz`, (2) porównaj `nowy.index()` ze `stan.index()` **zanim** nadpiszesz stary stan, (3) jeśli się różnią, zbuduj wiersz z opisów obu stanów i dopisz go przez `push_back`, (4) dopiero potem zapamiętaj nowy stan.

**Po uruchomieniu** (wśród linii `[OK]`) pojawi się wydruk dziennika przykładowego zamówienia:

```
Dziennik zamowienia Ady:
  nowe, do zaplaty 120 zl -> oplacone
  oplacone -> wyslane, przesylka PL123
  wyslane, przesylka PL123 -> dostarczone
Stan koncowy: dostarczone
```

**Wymagania:** `obsluz` i `opis` używają `std::visit`, `obsluz` sprawdza zdarzenie przez `std::get_if`, `czy_koncowy` używa `std::holds_alternative`, a `przetworz` porównuje `index()`.

---

## Zadanie 5: drzewo wyrażeń (praktyczne)

Kalkulator trzyma wyrażenie jako drzewo. Węzeł może być liczbą, zmienną (nazwa tekstem), sumą dowolnie wielu składników albo iloczynem dowolnie wielu czynników. Suma i iloczyn zawierają kolejne węzły, więc typ jest rekurencyjny. Wariant nie może zawierać samego siebie bezpośrednio, dlatego węzeł to struktura z wariantem w środku, a dzieci leżą w `std::vector<Wezel>` (od C++17 `std::vector` wolno zadeklarować dla jeszcze niekompletnego typu):

```cpp
struct Wezel;                                       // deklaracja wyprzedzająca
struct Suma    { std::vector<Wezel> skladniki; };
struct Iloczyn { std::vector<Wezel> czynniki; };
struct Wezel {
    std::variant<double, std::string, Suma, Iloczyn> wartosc;   // alternatywy 0, 1, 2, 3
};
```

Gotowe są funkcje budujące drzewo: `liczba(double)`, `zmienna(std::string)`, `suma(std::vector<Wezel>)`, `iloczyn(std::vector<Wezel>)`. Przykład: `suma({liczba(1), zmienna("x"), iloczyn({liczba(2), zmienna("y")})})` to wyrażenie `1 + x + 2 * y`. Gotowe są też pomocniki: `na_tekst(double)` (zapis liczby: `3` daje `"3"`, `2.5` daje `"2.5"`) oraz `polacz(czesci, separator)` (łączy napisy z wektora separatorem: `{"a", "b"}` i `" + "` dają `"a + b"`, a pusty wektor daje `""`).

**Do zrobienia w `zadanie5/main.cpp`.** Wszystkie trzy funkcje rozwiązujesz przez `std::visit` na polu `Wezel::wartosc`.

> Podpowiedzi ogólne (dla wszystkich trzech funkcji):
> - Wizytujesz pole `w.wartosc` (a nie sam węzeł `w`): `std::visit(overloaded{ ...cztery lambdy... }, w.wartosc)`.
> - Cztery lambdy obsługują kolejno: `double`, `std::string`, `Suma`, `Iloczyn`.
> - Dzieci węzła przetwarzasz, wywołując **tę samą funkcję** (rekurencja) wewnątrz lambdy. Lambda musi przechwycić pozostałe argumenty funkcji, więc zapisz ją jako `[&](const Suma& s) { ... }`.
> - Wszystkie lambdy w jednym `std::visit` muszą zwracać ten sam typ.

**a) `double oblicz(const Wezel& w, const std::map<std::string, double>& zmienne)`** zwraca wartość wyrażenia:

| Węzeł | Wartość |
| --- | --- |
| liczba | ta liczba |
| zmienna | jej wartość z mapy `zmienne`; jeśli zmiennej nie ma w mapie, funkcja rzuca `std::out_of_range` |
| suma | suma wartości składników (suma pusta daje `0`) |
| iloczyn | iloczyn wartości czynników (iloczyn pusty daje `1`) |

Wszystkie lambdy mają zwracać `double`.

> Podpowiedzi: `zmienne.at(nazwa)` zwraca wartość z mapy, a gdy klucza nie ma, sam rzuca `std::out_of_range`, więc nie musisz tego pisać. Sumę zacznij od `0`, iloczyn od `1` i przejdź pętlą po dzieciach: dla każdego dziecka dodaj (pomnóż przez) `oblicz(dziecko, zmienne)`.

**b) `std::string tekst(const Wezel& w)`** zwraca zapis tekstowy:

| Węzeł | Zapis |
| --- | --- |
| liczba | `na_tekst(liczba)` |
| zmienna | jej nazwa |
| suma | `"("`, składniki zapisane tekstem i połączone przez `" + "`, `")"` |
| iloczyn | `"("`, czynniki zapisane tekstem i połączone przez `" * "`, `")"` |

Przykład: wyrażenie z góry daje `"(1 + x + (2 * y))"`. Suma albo iloczyn bez dzieci daje `"()"`. Wszystkie lambdy mają zwracać `std::string`.

> Podpowiedź: w lambdzie dla `Suma` (i `Iloczyn`) zbuduj `std::vector<std::string>`: dla każdego dziecka dopisz (`push_back`) `tekst(dziecko)`. Potem wynik to `"(" + polacz(czesci, " + ") + ")"`. Lambda dla zmiennej może po prostu zwrócić nazwę.

**c) `Wezel podstaw(const Wezel& w, const std::string& nazwa, double wartosc)`** zwraca **nowe** drzewo o tej samej budowie, w którym każda zmienna o nazwie `nazwa` jest zastąpiona liczbą `wartosc`. Zmienne o innych nazwach i liczby zostają bez zmian. Drzewo `w` ma pozostać nietknięte. Wszystkie lambdy mają zwracać `Wezel` (napisz im jawnie `-> Wezel`). Wynik buduj gotowymi funkcjami `liczba`, `zmienna`, `suma`, `iloczyn`.

> Podpowiedzi: dla liczby zwróć `liczba(x)` (kopię liścia). Dla zmiennej: jeśli nazwa się zgadza, zwróć `liczba(wartosc)`, w przeciwnym razie `zmienna(nazwa)`. Dla sumy (i iloczynu) zbuduj `std::vector<Wezel>` z wynikami `podstaw(dziecko, nazwa, wartosc)` dla każdego dziecka, a na końcu zwróć `suma(std::move(dzieci))` (iloczyn analogicznie).

**Po uruchomieniu** (wśród linii `[OK]`) pojawi się przykład dla `x = 3` i `y = 4`:

```
wyrazenie: (1 + x + (2 * y))
wartosc:   12
po x = 3:  (1 + 3 + (2 * y))
```

**Wymagania:** wszystkie trzy funkcje używają `std::visit` na `Wezel::wartosc` i rekurencji; `podstaw` nie modyfikuje drzewa wejściowego.
