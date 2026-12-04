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
2. W każdej funkcji do uzupełnienia argumenty mają już nazwy, a pod nimi stoi linia `(void)name;`. Chroni ona przed ostrzeżeniem o nieużywanym argumencie, zanim zaczniesz go używać. Gdy użyjesz argumentu, tę linię możesz usunąć.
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
using Field = std::variant<std::string, int, double>;   // alternatywy 0, 1, 2
```

**Do zrobienia w `zadanie1/main.cpp`:**

**Część A: przewidywanie.** W funkcji `main` jest dziesięć wierszy, w których zamiast odpowiedzi stoi `"???"`. **Zanim skompilujesz program**, wpisz w każde miejsce swoją odpowiedź: numer aktywnej alternatywy (`0`, `1` albo `2`) albo `true` / `false`. Dopiero potem kompiluj i uruchom. Sprawdź, które przewidywania się nie sprawdziły, i wyjaśnij sobie dlaczego.

> Podpowiedź: przypomnij sobie reguły: która alternatywa jest aktywna po domyślnym utworzeniu wariantu, jak przypisanie wartości wybiera alternatywę, jak porównuje się dwa warianty o RÓŻNYCH aktywnych alternatywach i co zwraca `std::get_if`, gdy żądany typ nie jest aktywny.

**Część B: odczyt wartości.** Uzupełnij cztery funkcje:

| Funkcja | Wynik | Użyj |
| --- | --- | --- |
| `kind(const Field& p)` | `std::string`: `"tekst"`, `"calkowita"` albo `"rzeczywista"` zależnie od aktywnej alternatywy | `p.index()` |
| `is_number(const Field& p)` | `bool`: `true`, gdy w polu jest `int` albo `double` | `std::holds_alternative` |
| `int_or(const Field& p, int default_value)` | `int`: liczba z pola, a gdy aktywna jest inna alternatywa, wartość `default_value` | `std::get_if` (bez wyjątków) |
| `text_or_none(const Field& p)` | `std::string`: tekst z pola, a gdy aktywna jest inna alternatywa, `"(brak tekstu)"` | `std::get<std::string>` oraz `try` / `catch` |

**Podpowiedzi:**

- `p.index()` zwraca numer aktywnej alternatywy liczony od 0, w kolejności z listy w `std::variant<...>`. Wystarczy `switch` albo kilka `if`.
- `std::holds_alternative<T>(variant)` zwraca `bool`, a typ `T` podajesz jawnie w nawiasach `<>`. W `is_number` potrzebujesz dwóch takich pytań połączonych operatorem `||`.
- `std::get_if<T>(&variant)` przyjmuje **adres** wariantu i zwraca wskaźnik do wartości albo `nullptr`, gdy `T` nie jest aktywny. Dla `const Field&` wskaźnik ma typ `const int*`. Najpierw sprawdź wskaźnik w `if`, potem odczytaj `*ptr`. Liczba `0` jest poprawną liczbą całkowitą, więc nie myl jej z „brakiem”.
- `std::get<T>(variant)` zwraca referencję do wartości, a gdy `T` nie jest aktywny, rzuca `std::bad_variant_access`. Złap go przez referencję do `const`: `catch (const std::bad_variant_access&) { ... }`.
- Domyślnie utworzone `Field` zawiera **pusty tekst** (alternatywa 0), więc `text_or_none(Field{})` ma zwrócić `""`, a nie `"(brak tekstu)"`.

**Wymagania:** każda funkcja używa mechanizmu wskazanego w tabeli.

---

## Zadanie 2: gniazdo sesji (najprostsze)

Aplikacja trzyma w jednym „gnieździe” (`Slot`) informację, czy ktoś jest zalogowany. `Session` nie ma konstruktora domyślnego, więc gniazdo zaczyna jako `std::monostate`, czyli „pusta” alternatywa:

```cpp
struct Session {
    explicit Session(std::string u);   // brak konstruktora domyślnego
    std::string username;
};
using Slot = std::variant<std::monostate, Session>;   // alternatywy 0, 1
```

**Do zrobienia w `zadanie2/main.cpp`:**

**Część A: przewidywanie.** W funkcji `main` jest siedem wierszy z `"???"`. **Zanim skompilujesz program**, wpisz w każde miejsce odpowiedź: numer aktywnej alternatywy (`0` albo `1`), `true` / `false` albo nazwę użytkownika (sam tekst, bez cudzysłowów). Potem uruchom program i sprawdź swoje przewidywania.

> Podpowiedź: przypomnij sobie reguły: która alternatywa jest aktywna po domyślnym utworzeniu wariantu, czy kopia wariantu współdzieli wartość z oryginałem, czy ma własną, oraz co robi `swap` dla dwóch wariantów.

**Część B: funkcje.** Uzupełnij pięć funkcji:

| Funkcja | Co robi | Użyj |
| --- | --- | --- |
| `log_in(Slot& g, const std::string& username)` | zapisuje w gnieździe nową `Session` użytkownika; jeśli ktoś był już zalogowany, jego sesja zostaje zastąpiona | `g.emplace<Session>(...)` |
| `log_out(Slot& g)` | gniazdo wraca do stanu „nikt nie jest zalogowany” | przypisanie `std::monostate{}` |
| `is_logged_in(const Slot& g)` | `true`, gdy w gnieździe jest `Session` | `std::holds_alternative` |
| `current_user(const Slot& g)` | nazwa zalogowanego użytkownika albo `"nikt"` | `std::get_if` |
| `change_username(Slot& g, const std::string& new_username)` | jeśli ktoś jest zalogowany, zmienia nazwę użytkownika w **istniejącej** sesji na `new_username` i zwraca `true`; w przeciwnym razie nic nie zmienia (gniazdo ma zostać puste, nie tworzysz nowej sesji) i zwraca `false` | `std::get_if` |

**Podpowiedzi:**

- `variant.emplace<T>(args...)` niszczy dotychczasową wartość i tworzy w wariancie nowy obiekt typu `T`, przekazując argumenty do jego konstruktora. Tutaj argumentem jest nazwa użytkownika.
- Do wariantu można przypisać wartość jednej z jego alternatyw. Pusta alternatywa to `std::monostate{}`.
- `std::get_if<Session>(&g)` zwraca wskaźnik do sesji albo `nullptr`. Pole odczytasz przez wskaźnik: `ptr->username`.
- Dla **nie-const** wariantu `get_if` zwraca zwykły (nie-const) wskaźnik, przez który można zmienić wartość w wariancie na miejscu: `ptr->username = ...;`. Na tym polega `change_username`.

**Wymagania:** każda funkcja używa mechanizmu wskazanego w tabeli.

---

## Zadanie 3: płatności w kasie (konkretne)

Kasa przyjmuje płatności trzech rodzajów. Każdy rodzaj to osobna struktura (kwoty w pełnych złotych):

```cpp
struct Cash     { int amount; };
struct Card     { int amount; std::string last_digits; };   // 4 ostatnie cyfry karty
struct Transfer { int amount; std::string account; };       // np. "PL12"
using Payment = std::variant<Cash, Card, Transfer>;
```

W pliku jest też gotowy idiom `overloaded`, który skleja kilka lambd w jeden wizytor (od C++20 deklaracja pod nim jest zbędna, w C++17 jest potrzebna).

**Do zrobienia w `zadanie3/main.cpp`:**

**Część A: wizytor jako struktura.** Uzupełnij trzy `operator()` w strukturze `Describe` oraz funkcję `describe(const Payment&)`, która wywołuje `std::visit` z `Describe{}`. Opis płatności (kwoty zamieniaj na tekst przez `std::to_string`):

| Rodzaj | Wynik dla kwoty 50 zł |
| --- | --- |
| `Cash` | `"gotowka: 50 zl"` |
| `Card` z końcówką `1234` | `"karta ****1234: 50 zl"` |
| `Transfer` z kontem `PL12` | `"przelew z konta PL12: 50 zl"` |

> Podpowiedzi: `std::visit(visitor, variant)` wywołuje ten `operator()` wizytora, którego parametr pasuje do aktywnej alternatywy. Wszystkie `operator()` muszą zwracać ten sam typ (`std::string`). Teksty łącz operatorem `+`. Dodawanie działa od lewej, więc przy pierwszym `+` jedna ze stron musi być `std::string` (np. wynik `std::to_string` albo pole struktury). Dwóch literałów (`"a" + "b"`) nie da się dodać.

**Część B: lambda generyczna.** Funkcja `amount_of(const Payment&)` zwraca kwotę płatności. Wszystkie rodzaje mają pole `amount`, więc wystarczy jedna lambda `[](const auto& x) { ... }`.

> Podpowiedź: lambda z parametrem `const auto&` jest szablonem. Kompilator tworzy jej osobną wersję dla każdej alternatywy wariantu. W każdej wersji `x` ma inny typ, ale wszystkie mają pole `amount`.

**Część C: zestaw lambd.** Funkcja `commission(const Payment&)` zwraca prowizję kasy w pełnych złotych (dzielenie całkowite). Użyj `std::visit` z `overloaded{...}`, po jednej lambdzie na rodzaj:

| Rodzaj | Prowizja |
| --- | --- |
| `Cash` | `0` |
| `Card` | 2% kwoty, czyli `amount * 2 / 100` |
| `Transfer` | `1` (stała, niezależnie od kwoty) |

> Podpowiedzi: szkielet wywołania to `std::visit(overloaded{ lambda1, lambda2, lambda3 }, p)`, gdzie każda lambda ma parametr typu jednego rodzaju płatności, np. `[](const Card& card) { ... }`. Wszystkie lambdy muszą zwracać ten sam typ (`int`). Parametr, którego nie używasz, możesz zostawić bez nazwy.

**Część D: nowy rodzaj płatności.** W pliku jest już zdefiniowana struktura `struct Blik { int amount; int code; };`, ale nie należy ona jeszcze do `Payment`.

1. Dopisz `Blik` jako czwartą alternatywę, na końcu listy `Payment`.
2. Skompiluj program. Kompilacja ma się zatrzymać w funkcjach, które nie umieją obsłużyć `Blik`. Zobacz, które to funkcje, a które skompilowały się bez zmian.
3. Uzupełnij brakujące obsługi: `describe` dla `Blik` daje `"blik: 50 zl"`, a `commission` dla `Blik` to 1% kwoty, czyli `amount / 100`.
4. Odkomentuj linię `// #define ENABLE_BLIK` (w komentarzu przy części D), żeby włączyć testy `Blik`. Dopóki jej nie odkomentujesz, program nie wypisze `Wszystko OK.`

> Podpowiedzi: komunikaty błędów szablonów są długie. Szukaj pierwszej linii z `error:` oraz linii `required from here`, która wskazuje na Twój kod (funkcję, w której jest `std::visit`). W strukturze `Describe` dopisz czwarty `operator()` dla `Blik`, a w `commission` czwartą lambdę.

**Wymagania:** część A używa wizytora w postaci struktury, część B jednej lambdy generycznej, część C `overloaded`. Część D wykonujesz przez dopisanie `Blik` do wariantu (nie przez zmianę testów).

---

## Zadanie 4: zamówienie w sklepie internetowym (praktyczne)

Zamówienie przechodzi przez stany: nowe, opłacone, wysłane, dostarczone albo anulowane (w kodzie: `New`, `Paid`, `Shipped`, `Delivered`, `Cancelled`). Każdy stan to osobna struktura, która trzyma tylko te dane, które mają w nim sens (numer przesyłki istnieje dopiero w stanie wysłanym). Zmiany stanu wywołują zdarzenia: wpłata (`Payment`), wysyłka (`Dispatch`), odbiór (`Receipt`) i anulowanie (`Cancellation`). Stany i zdarzenia to dwa osobne warianty:

```cpp
struct New       { std::string customer; int amount_due; };   // kwota w pełnych złotych
struct Paid      { std::string customer; };
struct Shipped   { std::string customer; std::string tracking_number; };
struct Delivered { std::string customer; };
struct Cancelled { std::string reason; };
using State = std::variant<New, Paid, Shipped, Delivered, Cancelled>;

struct Payment      { int amount; };
struct Dispatch     { std::string number; };
struct Receipt      {};
struct Cancellation { std::string reason; };
using Event = std::variant<Payment, Dispatch, Receipt, Cancellation>;
```

**Do zrobienia w `zadanie4/main.cpp`:**

**a) `State handle(const State& state, const Event& event)`** zwraca nowy stan po jednym zdarzeniu. Reguły:

| Stan | Zdarzenie | Nowy stan |
| --- | --- | --- |
| `New` | `Payment` z kwotą równą `amount_due` | `Paid` (ten sam klient) |
| `New` | `Cancellation` | `Cancelled` (powód ze zdarzenia) |
| `Paid` | `Dispatch` | `Shipped` (ten sam klient, numer ze zdarzenia) |
| `Paid` | `Cancellation` | `Cancelled` (powód ze zdarzenia) |
| `Shipped` | `Receipt` | `Delivered` (ten sam klient) |

Każda para stan + zdarzenie, której nie ma w tabeli, nie zmienia stanu: funkcja zwraca ten sam stan razem z jego danymi. W szczególności wpłata o innej kwocie niż `amount_due` jest ignorowana, wysłanego zamówienia nie można anulować, a `Delivered` i `Cancelled` to stany końcowe.

> Podpowiedzi:
> 1. Użyj `std::visit` po **stanie**, z osobną lambdą na każdy z pięciu stanów (także końcowych), sklejonymi przez `overloaded`: `std::visit(overloaded{ [&](const New& s) -> State { ... }, ... }, state)`.
> 2. `[&]` pozwala lambdzie użyć parametru `event`.
> 3. Rodzaj zdarzenia sprawdzasz w środku lambdy: `if (const Payment* payment = std::get_if<Payment>(&event)) { /* tu wolno użyć payment->amount */ }`.
> 4. Lambdy zwracają różne typy (`Paid`, `Cancelled`, `New`...), więc każda potrzebuje jawnego `-> State`.
> 5. „Bez zmiany” oznacza po prostu `return s;`.

**b) `std::string describe(const State& state)`:**

| Stan | Wynik |
| --- | --- |
| `New` | `"nowe, do zaplaty 120 zl"` |
| `Paid` | `"oplacone"` |
| `Shipped` | `"wyslane, przesylka PL123"` |
| `Delivered` | `"dostarczone"` |
| `Cancelled` | `"anulowane: brak towaru"` |

> Podpowiedzi: wszystkie gałęzie `std::visit` muszą zwracać ten sam typ, `std::string`. Sam literał `"oplacone"` ma typ `const char*`, więc w lambdach bez składania tekstu napisz `std::string("oplacone")`. Liczbę zamienisz na tekst przez `std::to_string`.

**c) `bool is_final(const State& state)`** zwraca `true` dla `Delivered` i `Cancelled`. Użyj `std::holds_alternative`.

> Podpowiedź: dwa wywołania `std::holds_alternative<T>(state)` połączone operatorem `||`.

**d) `State process(State state, const std::vector<Event>& events, std::vector<std::string>& journal)`** obsługuje zdarzenia po kolei, zaczynając od podanego stanu, i zwraca stan końcowy. Za każdym razem, gdy zdarzenie **zmienia rodzaj stanu** (porównaj `index()` przed i po), dopisz na końcu `journal` wiersz `describe(old_state) + " -> " + describe(new_state)`. Zdarzenia zignorowane nie trafiają do dziennika. Wiersze już obecne w `journal` zostają nietknięte.

> Podpowiedź: pętla po zdarzeniach (`for (const Event& event : events)`). W każdym obrocie: (1) policz nowy stan przez `handle`, (2) porównaj `new_state.index()` ze `state.index()` **zanim** nadpiszesz stary stan, (3) jeśli się różnią, zbuduj wiersz z opisów obu stanów i dopisz go przez `push_back`, (4) dopiero potem zapamiętaj nowy stan.

**Po uruchomieniu** (wśród linii `[OK]`) pojawi się wydruk dziennika przykładowego zamówienia:

```
Dziennik zamowienia Ady:
  nowe, do zaplaty 120 zl -> oplacone
  oplacone -> wyslane, przesylka PL123
  wyslane, przesylka PL123 -> dostarczone
Stan koncowy: dostarczone
```

**Wymagania:** `handle` i `describe` używają `std::visit`, `handle` sprawdza zdarzenie przez `std::get_if`, `is_final` używa `std::holds_alternative`, a `process` porównuje `index()`.

---

## Zadanie 5: drzewo wyrażeń (praktyczne)

Kalkulator trzyma wyrażenie jako drzewo. Węzeł może być liczbą, zmienną (nazwa tekstem), sumą dowolnie wielu składników albo iloczynem dowolnie wielu czynników. Suma i iloczyn zawierają kolejne węzły, więc typ jest rekurencyjny. Wariant nie może zawierać samego siebie bezpośrednio, dlatego węzeł (`Node`) to struktura z wariantem w środku, a dzieci leżą w `std::vector<Node>`:

```cpp
struct Node;                                       // deklaracja wyprzedzająca
struct Sum     { std::vector<Node> terms; };
struct Product { std::vector<Node> factors; };
struct Node {
    std::variant<double, std::string, Sum, Product> value;   // alternatywy 0, 1, 2, 3
};
```

**Niekompletny typ w `std::vector`.** W chwili deklaracji `Sum` i `Product` struktura `Node` jest jeszcze niekompletna (istnieje tylko deklaracja wyprzedzająca), a mimo to `std::vector<Node>` jako typ pola jest poprawne. Od C++17 gwarantuje to standard dla `std::vector`, `std::list` i `std::forward_list` (dla innych kontenerów, np. `std::map`, takiej gwarancji nie ma). Jest jeden warunek: typ elementu musi być kompletny, zanim użyjesz jakiejkolwiek składowej wektora (konstruktora, destruktora, `size()`, `push_back()` itd.). Tutaj jest on spełniony, bo `Node` zostaje w pełni zdefiniowany, zanim jakikolwiek obiekt `Sum` lub `Product` zostanie utworzony, skopiowany albo zniszczony.

Gotowe są funkcje budujące drzewo: `number(double)`, `variable(std::string)`, `sum(std::vector<Node>)`, `product(std::vector<Node>)`. Przykład: `sum({number(1), variable("x"), product({number(2), variable("y")})})` to wyrażenie `1 + x + 2 * y`. Gotowe są też pomocniki: `number_to_text(double)` (zapis liczby: `3` daje `"3"`, `2.5` daje `"2.5"`) oraz `join(parts, separator)` (łączy napisy z wektora separatorem: `{"a", "b"}` i `" + "` dają `"a + b"`, a pusty wektor daje `""`).

**Do zrobienia w `zadanie5/main.cpp`.** Wszystkie trzy funkcje rozwiązujesz przez `std::visit` na polu `Node::value`.

> Podpowiedzi ogólne (dla wszystkich trzech funkcji):
> - Wizytujesz pole `node.value` (a nie sam węzeł `node`): `std::visit(overloaded{ ...cztery lambdy... }, node.value)`.
> - Cztery lambdy obsługują kolejno: `double`, `std::string`, `Sum`, `Product`.
> - Dzieci węzła przetwarzasz, wywołując **tę samą funkcję** (rekurencja) wewnątrz lambdy. Lambda musi przechwycić pozostałe argumenty funkcji, więc zapisz ją jako `[&](const Sum& s) { ... }`.
> - Wszystkie lambdy w jednym `std::visit` muszą zwracać ten sam typ.

**a) `double evaluate(const Node& node, const std::map<std::string, double>& variables)`** zwraca wartość wyrażenia:

| Węzeł | Wartość |
| --- | --- |
| liczba | ta liczba |
| zmienna | jej wartość z mapy `variables`; jeśli zmiennej nie ma w mapie, funkcja rzuca `std::out_of_range` |
| suma | suma wartości składników (suma pusta daje `0`) |
| iloczyn | iloczyn wartości czynników (iloczyn pusty daje `1`) |

Wszystkie lambdy mają zwracać `double`.

> Podpowiedzi: `variables.at(name)` zwraca wartość z mapy, a gdy klucza nie ma, sam rzuca `std::out_of_range`, więc nie musisz tego pisać. Sumę zacznij od `0`, iloczyn od `1` i przejdź pętlą po dzieciach: dla każdego dziecka dodaj (pomnóż przez) `evaluate(child, variables)`.

**b) `std::string to_text(const Node& node)`** zwraca zapis tekstowy:

| Węzeł | Zapis |
| --- | --- |
| liczba | `number_to_text(x)` |
| zmienna | jej nazwa |
| suma | `"("`, składniki zapisane tekstem i połączone przez `" + "`, `")"` |
| iloczyn | `"("`, czynniki zapisane tekstem i połączone przez `" * "`, `")"` |

Przykład: wyrażenie z góry daje `"(1 + x + (2 * y))"`. Suma albo iloczyn bez dzieci daje `"()"`. Wszystkie lambdy mają zwracać `std::string`.

> Podpowiedź: w lambdzie dla `Sum` (i `Product`) zbuduj `std::vector<std::string>`: dla każdego dziecka dopisz (`push_back`) `to_text(child)`. Potem wynik to `"(" + join(parts, " + ") + ")"`. Lambda dla zmiennej może po prostu zwrócić nazwę.

**c) `Node substitute(const Node& node, const std::string& name, double replacement)`** zwraca **nowe** drzewo o tej samej budowie, w którym każda zmienna o nazwie `name` jest zastąpiona liczbą `replacement`. Zmienne o innych nazwach i liczby zostają bez zmian. Drzewo `node` ma pozostać nietknięte. Wszystkie lambdy mają zwracać `Node` (napisz im jawnie `-> Node`). Wynik buduj gotowymi funkcjami `number`, `variable`, `sum`, `product`.

> Podpowiedzi: dla liczby zwróć `number(x)` (kopię liścia). Dla zmiennej: jeśli nazwa się zgadza, zwróć `number(replacement)`, w przeciwnym razie `variable(name)`. Dla sumy (i iloczynu) zbuduj `std::vector<Node>` z wynikami `substitute(child, name, replacement)` dla każdego dziecka, a na końcu zwróć `sum(std::move(children))` (iloczyn analogicznie).

**Po uruchomieniu** (wśród linii `[OK]`) pojawi się przykład dla `x = 3` i `y = 4`:

```
wyrazenie: (1 + x + (2 * y))
wartosc:   12
po x = 3:  (1 + 3 + (2 * y))
```

**Wymagania:** wszystkie trzy funkcje używają `std::visit` na `Node::value` i rekurencji; `substitute` nie modyfikuje drzewa wejściowego.
