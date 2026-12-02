// ============================================================================
//  ZADANIE 1: Pole formularza                                  [najprostsze]
// ============================================================================
//
//  OPIS
//    Pole formularza może zawierać tekst, liczbę całkowitą albo liczbę
//    rzeczywistą:
//
//        using Pole = std::variant<std::string, int, double>;
//
//    Sprawdzisz, co dzieje się z wariantem po przypisaniach, i przećwiczysz
//    trzy sposoby pytania wariantu o jego zawartość.
//
//  CO ROBISZ
//    CZĘŚĆ A  Przewidywanie: wpisujesz odpowiedzi w miejsce "???" (w main).
//    CZĘŚĆ B  Uzupełniasz cztery funkcje: rodzaj, czy_liczba,
//             calkowita_lub, tekst_lub_brak.
//
//  JAK SPRAWDZIĆ
//    Skompiluj i uruchom program. [OK] = test zaliczony, [BLAD] = do poprawy.
//    Zadanie jest skończone, gdy program wypisze "Wszystko OK." (kod 0).
//
//  Pełna treść: zadania.md, zadanie 1.
// ============================================================================

#include <exception>
#include <iostream>
#include <string>
#include <type_traits>
#include <variant>

// ============================================================================
//  NARZĘDZIA TESTOWE (nie zmieniaj)
// ============================================================================

static int failures = 0;

// Porównuje wynik z oczekiwaniem i wypisuje wiersz raportu.
static void check(const std::string& expr, const std::string& actual,
    const std::string& expected) {
    const bool ok = (actual == expected);
    std::cout << (ok ? "[OK]   " : "[BLAD] ") << expr << " -> " << actual;
    if (!ok) std::cout << "   (oczekiwano: " << expected << ")";
    std::cout << '\n';
    if (!ok) ++failures;
}

#define CHECK(...)                                                  \
    do {                                                            \
        if (__VA_ARGS__) {                                          \
            std::cout << "[OK]   " << #__VA_ARGS__ << '\n';         \
        } else {                                                    \
            std::cout << "[BLAD] " << #__VA_ARGS__ << '\n';         \
            ++failures;                                             \
        }                                                           \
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

static std::string yes_no(bool value) { return value ? "true" : "false"; }

// ============================================================================
//  TWOJE ZADANIE
// ============================================================================

using Pole = std::variant<std::string, int, double>;
//                        numer 0      1    2

// ----------------------------------------------------------------------------
//  CZĘŚĆ A: przewidywanie  -->  wpisz odpowiedzi w main(), wiersze z "???"
// ----------------------------------------------------------------------------
//  Zanim skompilujesz program, zastąp każde "???" swoją odpowiedzią:
//    - numerem aktywnej alternatywy (0, 1 albo 2), albo
//    - słowem true / false.
//  Dopiero potem uruchom program i sprawdź, które przewidywania się nie
//  sprawdziły.

// ----------------------------------------------------------------------------
//  CZĘŚĆ B: odczyt wartości
// ----------------------------------------------------------------------------

// ............................................................................
//  B1. rodzaj
// ............................................................................
//  ZADANIE:     Zwróć nazwę aktywnej alternatywy:
//                 0 -> "tekst",  1 -> "calkowita",  2 -> "rzeczywista".
//  UŻYJ:        p.index()
std::string rodzaj(const Pole& p) {
    (void)p;
    return "TODO";
}

// ............................................................................
//  B2. czy_liczba
// ............................................................................
//  ZADANIE:     Zwróć true, gdy w polu jest liczba (int albo double).
//  UŻYJ:        std::holds_alternative
bool czy_liczba(const Pole& p) {
    (void)p;
    return false;
}

// ............................................................................
//  B3. calkowita_lub
// ............................................................................
//  ZADANIE:     Zwróć liczbę całkowitą z pola. Gdy aktywna jest inna
//               alternatywa, zwróć wartość `domyslna`.
//  UŻYJ:        std::get_if (bez wyjątków)
int calkowita_lub(const Pole& p, int domyslna) {
    (void)p;
    (void)domyslna;
    return -1000;
}

// ............................................................................
//  B4. tekst_lub_brak
// ............................................................................
//  ZADANIE:     Zwróć tekst z pola. Gdy aktywna jest inna alternatywa,
//               zwróć "(brak tekstu)".
//  UŻYJ:        std::get<std::string> oraz try / catch
std::string tekst_lub_brak(const Pole& p) {
    (void)p;
    return "TODO";
}

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
//  (jedyny wyjątek: odpowiedzi "???" w części A)
// ============================================================================

static_assert(std::variant_size_v<Pole> == 3, "Pole ma miec trzy alternatywy");

int main() {
    section("CZESC A: przewidywanie", [] {
        // Wpisz w miejsce "???": numer alternatywy (0, 1, 2) albo true / false.
        Pole p;
        check("p.index() po: Pole p;", std::to_string(p.index()), "???");
        p = 42;
        check("p.index() po: p = 42;", std::to_string(p.index()), "???");
        p = 2.5;
        check("p.index() po: p = 2.5;", std::to_string(p.index()), "???");
        p = std::string("abc");
        check("p.index() po: p = std::string(\"abc\");", std::to_string(p.index()), "???");
        p.emplace<int>(7);
        check("p.index() po: p.emplace<int>(7);", std::to_string(p.index()), "???");

        Pole a = 1;
        Pole b = 1.0;
        Pole c = std::string("z");
        check("a == b", yes_no(a == b), "???");
        check("a < b", yes_no(a < b), "???");
        check("c < a", yes_no(c < a), "???");
        check("std::holds_alternative<double>(b)", yes_no(std::holds_alternative<double>(b)), "???");
        check("std::get_if<int>(&b) == nullptr", yes_no(std::get_if<int>(&b) == nullptr), "???");
        });

    section("CZESC B: odczyt wartosci", [] {
        CHECK(rodzaj(Pole{ std::string("x") }) == "tekst");
        CHECK(rodzaj(Pole{ 5 }) == "calkowita");
        CHECK(rodzaj(Pole{ 5.5 }) == "rzeczywista");

        CHECK(czy_liczba(Pole{ 5 }));
        CHECK(czy_liczba(Pole{ 5.5 }));
        CHECK(!czy_liczba(Pole{ std::string("5") }));

        CHECK(calkowita_lub(Pole{ 7 }, -1) == 7);
        CHECK(calkowita_lub(Pole{ 0 }, 99) == 0);
        CHECK(calkowita_lub(Pole{ 2.5 }, -1) == -1);
        CHECK(calkowita_lub(Pole{ std::string("7") }, -1) == -1);

        CHECK(tekst_lub_brak(Pole{ std::string("abc") }) == "abc");
        CHECK(tekst_lub_brak(Pole{ 5 }) == "(brak tekstu)");
        CHECK(tekst_lub_brak(Pole{ 2.5 }) == "(brak tekstu)");
        CHECK(tekst_lub_brak(Pole{}) == "");   // domyślnie: pusty tekst
        });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
