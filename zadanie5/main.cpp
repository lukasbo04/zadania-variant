// ============================================================================
//  ZADANIE 5: Drzewo wyrażeń                                   [praktyczne]
// ============================================================================
//
//  OPIS
//    Kalkulator trzyma wyrażenie jako drzewo. Węzeł może być:
//      - liczbą (double),
//      - zmienną (nazwa jako std::string),
//      - sumą dowolnie wielu składników,
//      - iloczynem dowolnie wielu czynników.
//    Suma i iloczyn zawierają kolejne węzły, więc typ jest rekurencyjny.
//
//    Wariant nie może zawierać samego siebie bezpośrednio, dlatego węzeł to
//    struktura Wezel z wariantem w środku, a dzieci leżą w std::vector<Wezel>
//    (od C++17 vector wolno zadeklarować dla jeszcze niekompletnego typu).
//
//    Typy i funkcje budujące drzewo (liczba, zmienna, suma, iloczyn) są
//    gotowe. Przykład: suma({liczba(1), zmienna("x")}) to wyrażenie 1 + x.
//
//  CO ROBISZ
//    a) oblicz    wartość wyrażenia dla podanych wartości zmiennych,
//    b) tekst     wyrażenie zapisane tekstem z nawiasami,
//    c) podstaw   nowe drzewo, w którym zmienna zastąpiona jest liczbą.
//
//    Wszystkie trzy funkcje piszesz przez std::visit na polu Wezel::wartosc.
//
//  JAK SPRAWDZIĆ
//    Skompiluj i uruchom program. [OK] = test zaliczony, [BLAD] = do poprawy.
//    Zadanie jest skończone, gdy program wypisze "Wszystko OK." (kod 0).
//
//  Pełna treść: zadania.md, zadanie 5.
// ============================================================================

#include <cstddef>
#include <exception>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <variant>
#include <vector>

// ============================================================================
//  NARZĘDZIA TESTOWE (nie zmieniaj)
// ============================================================================

static int failures = 0;

#define CHECK(...)                                                  \
    do {                                                            \
        if (__VA_ARGS__) {                                          \
            std::cout << "[OK]   " << #__VA_ARGS__ << '\n';         \
        } else {                                                    \
            std::cout << "[BLAD] " << #__VA_ARGS__ << '\n';         \
            ++failures;                                             \
        }                                                           \
    } while (0)

// Sprawdza, czy wyrażenie rzuca wyjątek podanego typu.
#define CHECK_THROWS(TypWyjatku, ...)                                      \
    do {                                                                   \
        bool zlapano = false;                                              \
        try {                                                              \
            (void)(__VA_ARGS__);                                           \
        } catch (const TypWyjatku&) {                                      \
            zlapano = true;                                                \
        } catch (...) {                                                    \
        }                                                                  \
        if (zlapano) {                                                     \
            std::cout << "[OK]   rzuca " #TypWyjatku ": " #__VA_ARGS__ << '\n'; \
        } else {                                                           \
            std::cout << "[BLAD] nie rzuca " #TypWyjatku ": " #__VA_ARGS__ << '\n'; \
            ++failures;                                                    \
        }                                                                  \
    } while (0)

// Uruchamia fragment testów; nieobsłużony wyjątek to błąd, a nie awaria.
template <class F>
static void section(const char* title, F body) {
    std::cout << "\n== " << title << " ==\n";
    try {
        body();
    }
    catch (const std::exception& e) {
        std::cout << "[BLAD] wyjatek: " << e.what() << '\n';
        ++failures;
    }
}

// ============================================================================
//  TWOJE ZADANIE
// ============================================================================

// ----------------------------------------------------------------------------
//  GOTOWE: idiom "overloaded"
// ----------------------------------------------------------------------------
//  Skleja kilka lambd w jeden obiekt z wieloma operator(). Nie musisz go
//  używać, jeśli wolisz wizytor w postaci struktury.
template <class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

// ----------------------------------------------------------------------------
//  GOTOWE: drzewo wyrażeń
// ----------------------------------------------------------------------------
struct Wezel;                                      // deklaracja wyprzedzająca

struct Suma { std::vector<Wezel> skladniki; };
struct Iloczyn { std::vector<Wezel> czynniki; };

struct Wezel {
    std::variant<double, std::string, Suma, Iloczyn> wartosc;
    //           0       1            2     3
};

// Funkcje budujące drzewo.
Wezel liczba(double x) { return Wezel{ x }; }
Wezel zmienna(std::string nazwa) { return Wezel{ std::move(nazwa) }; }
Wezel suma(std::vector<Wezel> v) { return Wezel{ Suma{ std::move(v) } }; }
Wezel iloczyn(std::vector<Wezel> v) { return Wezel{ Iloczyn{ std::move(v) } }; }

// Przykład: wyrażenie 1 + x + 2 * y
//   suma({liczba(1), zmienna("x"), iloczyn({liczba(2), zmienna("y")})})

// ----------------------------------------------------------------------------
//  GOTOWE: pomocniki do zapisu tekstowego (przydadzą się w funkcji tekst)
// ----------------------------------------------------------------------------
//  na_tekst(3)    daje "3"
//  na_tekst(2.5)  daje "2.5"
[[maybe_unused]] static std::string na_tekst(double x) {
    std::ostringstream os;
    os << x;
    return os.str();
}

//  polacz({"a", "b", "c"}, " + ")  daje "a + b + c"
//  polacz({}, " + ")               daje ""
[[maybe_unused]] static std::string polacz(const std::vector<std::string>& czesci,
    const std::string& separator) {
    std::string wynik;
    for (std::size_t i = 0; i < czesci.size(); ++i) {
        if (i > 0) wynik += separator;
        wynik += czesci[i];
    }
    return wynik;
}

// ----------------------------------------------------------------------------
//  WSKAZÓWKI OGÓLNE (dla wszystkich trzech funkcji)
// ----------------------------------------------------------------------------
//    - Wizytujesz pole w.wartosc (a nie sam węzeł w):
//          std::visit(overloaded{ ...cztery lambdy... }, w.wartosc);
//    - Cztery lambdy: dla double, dla std::string, dla Suma, dla Iloczyn.
//    - Dzieci węzła przetwarzasz, wywołując TĘ SAMĄ funkcję (rekurencja)
//      wewnątrz lambdy. Lambda musi przechwycić pozostałe argumenty funkcji:
//      zapisz ją jako [&](const Suma& s) { ... }.
//    - Wszystkie lambdy w jednym std::visit muszą zwracać ten sam typ.

// ----------------------------------------------------------------------------
//  a) oblicz
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć wartość wyrażenia:
//
//                 liczba   ->  ta liczba
//                 zmienna  ->  jej wartość z mapy `zmienne`; gdy zmiennej
//                              nie ma w mapie, rzuć std::out_of_range
//                 suma     ->  suma wartości składników (suma pusta = 0)
//                 iloczyn  ->  iloczyn wartości czynników (iloczyn pusty = 1)
//
//  UŻYJ:        std::visit; wszystkie lambdy zwracają double
double oblicz(const Wezel& w, const std::map<std::string, double>& zmienne) {
    (void)w;
    (void)zmienne;
    return -1.0;
}

// ----------------------------------------------------------------------------
//  b) tekst
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć zapis tekstowy wyrażenia:
//
//                 liczba   ->  na_tekst(liczba)
//                 zmienna  ->  jej nazwa
//                 suma     ->  "(" + składniki połączone przez " + " + ")"
//                 iloczyn  ->  "(" + czynniki połączone przez " * " + ")"
//
//               Przykład:  1 + x + 2 * y  daje  "(1 + x + (2 * y))".
//               Suma albo iloczyn bez dzieci daje "()".
//
//  UŻYJ:        std::visit, polacz, na_tekst; lambdy zwracają std::string
std::string tekst(const Wezel& w) {
    (void)w;
    return "TODO";
}

// ----------------------------------------------------------------------------
//  c) podstaw
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć NOWE drzewo o tej samej budowie, w którym każda zmienna
//               o nazwie `nazwa` jest zastąpiona liczbą `wartosc`.
//               Zmienne o innych nazwach i liczby zostają bez zmian.
//               Drzewo wejściowe `w` ma pozostać nietknięte.
//
//  UŻYJ:        std::visit; wszystkie lambdy zwracają Wezel ("-> Wezel");
//               wynik buduj funkcjami liczba, zmienna, suma, iloczyn
Wezel podstaw(const Wezel& w, const std::string& nazwa, double wartosc) {
    (void)w;
    (void)nazwa;
    (void)wartosc;
    return Wezel{};
}

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
// ============================================================================

int main() {
    using Zmienne = std::map<std::string, double>;

    section("a) oblicz", [] {
        CHECK(oblicz(liczba(2.5), {}) == 2.5);
        CHECK(oblicz(zmienna("x"), { { "x", 4 } }) == 4);
        CHECK(oblicz(suma({ liczba(1), liczba(2), liczba(3.5) }), {}) == 6.5);
        CHECK(oblicz(iloczyn({ liczba(2), liczba(3), liczba(4) }), {}) == 24);
        CHECK(oblicz(suma({}), {}) == 0);
        CHECK(oblicz(iloczyn({}), {}) == 1);

        // (1 + x + (2 * y)) dla x = 3, y = 4
        const Wezel e = suma({ liczba(1), zmienna("x"), iloczyn({ liczba(2), zmienna("y") }) });
        CHECK(oblicz(e, { { "x", 3 },{ "y", 4 } }) == 12);
        CHECK(oblicz(e, { { "x", 0 },{ "y", 0 } }) == 1);

        // (((a * 2) + 1) * a) dla a = 3
        const Wezel g = iloczyn({ suma({ iloczyn({ zmienna("a"), liczba(2) }), liczba(1) }), zmienna("a") });
        CHECK(oblicz(g, { { "a", 3 } }) == 21);

        CHECK_THROWS(std::out_of_range, oblicz(zmienna("brak"), {}));
        CHECK_THROWS(std::out_of_range, oblicz(e, { { "x", 3 } }));   // brakuje y
        });

    section("b) tekst", [] {
        CHECK(tekst(liczba(3)) == "3");
        CHECK(tekst(liczba(2.5)) == "2.5");
        CHECK(tekst(zmienna("x")) == "x");
        CHECK(tekst(suma({ liczba(1), liczba(2) })) == "(1 + 2)");
        CHECK(tekst(iloczyn({ liczba(2), liczba(3), zmienna("z") })) == "(2 * 3 * z)");
        CHECK(tekst(suma({})) == "()");
        CHECK(tekst(iloczyn({})) == "()");

        const Wezel e = suma({ liczba(1), zmienna("x"), iloczyn({ liczba(2), zmienna("y") }) });
        CHECK(tekst(e) == "(1 + x + (2 * y))");

        const Wezel g = iloczyn({ suma({ iloczyn({ zmienna("a"), liczba(2) }), liczba(1) }), zmienna("a") });
        CHECK(tekst(g) == "(((a * 2) + 1) * a)");
        });

    section("c) podstaw", [] {
        const Wezel e = suma({ liczba(1), zmienna("x"), iloczyn({ liczba(2), zmienna("y") }) });

        const Wezel p = podstaw(e, "x", 3);
        CHECK(tekst(p) == "(1 + 3 + (2 * y))");
        CHECK(oblicz(p, { { "y", 4 } }) == 12);

        // Drzewo wejściowe zostaje nietknięte.
        CHECK(tekst(e) == "(1 + x + (2 * y))");

        // Podstawienie dwóch zmiennych po kolei daje wyrażenie bez zmiennych.
        const Wezel pp = podstaw(p, "y", 4);
        CHECK(tekst(pp) == "(1 + 3 + (2 * 4))");
        CHECK(oblicz(pp, {}) == 12);

        // Inna nazwa: nic się nie zmienia.
        CHECK(tekst(podstaw(e, "z", 100)) == "(1 + x + (2 * y))");

        // Liście i wielokrotne wystąpienie zmiennej.
        CHECK(tekst(podstaw(zmienna("x"), "x", 7)) == "7");
        CHECK(tekst(podstaw(zmienna("x"), "y", 7)) == "x");
        CHECK(tekst(podstaw(liczba(5), "x", 7)) == "5");
        const Wezel g = iloczyn({ suma({ iloczyn({ zmienna("a"), liczba(2) }), liczba(1) }), zmienna("a") });
        CHECK(tekst(podstaw(g, "a", 3)) == "(((3 * 2) + 1) * 3)");
        CHECK(oblicz(podstaw(g, "a", 3), {}) == 21);
        CHECK(tekst(podstaw(suma({}), "x", 1)) == "()");
        });

    section("Przyklad: x = 3, y = 4", [] {
        const Wezel e = suma({ liczba(1), zmienna("x"), iloczyn({ liczba(2), zmienna("y") }) });
        const Zmienne wartosci = { { "x", 3 },{ "y", 4 } };
        std::cout << "wyrazenie: " << tekst(e) << '\n';
        std::cout << "wartosc:   " << oblicz(e, wartosci) << '\n';
        std::cout << "po x = 3:  " << tekst(podstaw(e, "x", 3)) << '\n';
        });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
