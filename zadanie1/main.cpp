// ============================================================================
//  ZADANIE 1: Pole formularza                                  [najprostsze]
// ============================================================================
//
//  OPIS
//    Pole formularza może zawierać tekst, liczbę całkowitą albo liczbę
//    rzeczywistą:
//
//        using Field = std::variant<std::string, int, double>;
//
//    Sprawdzisz, co dzieje się z wariantem po przypisaniach, i przećwiczysz
//    trzy sposoby pytania wariantu o jego zawartość.
//
//  CO ROBISZ
//    CZĘŚĆ A  Przewidywanie: wpisujesz odpowiedzi w miejsce "???" (w main).
//    CZĘŚĆ B  Uzupełniasz cztery funkcje: kind, is_number,
//             int_or, text_or_none.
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

using Field = std::variant<std::string, int, double>;
//                         numer 0      1    2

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
//  B1. kind
// ............................................................................
//  ZADANIE:     Zwróć nazwę aktywnej alternatywy:
//                 0 -> "tekst",  1 -> "calkowita",  2 -> "rzeczywista".
//  UŻYJ:        p.index()
std::string kind(const Field& p) {
    (void)p;
    return "TODO";
}

// ............................................................................
//  B2. is_number
// ............................................................................
//  ZADANIE:     Zwróć true, gdy w polu jest liczba (int albo double).
//  UŻYJ:        std::holds_alternative
bool is_number(const Field& p) {
    (void)p;
    return false;
}

// ............................................................................
//  B3. int_or
// ............................................................................
//  ZADANIE:     Zwróć liczbę całkowitą z pola. Gdy aktywna jest inna
//               alternatywa, zwróć wartość `default_value`.
//  UŻYJ:        std::get_if (bez wyjątków)
int int_or(const Field& p, int default_value) {
    (void)p;
    (void)default_value;
    return -1000;
}

// ............................................................................
//  B4. text_or_none
// ............................................................................
//  ZADANIE:     Zwróć tekst z pola. Gdy aktywna jest inna alternatywa,
//               zwróć "(brak tekstu)".
//  UŻYJ:        std::get<std::string> oraz try / catch
std::string text_or_none(const Field& p) {
    (void)p;
    return "TODO";
}

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
//  (jedyny wyjątek: odpowiedzi "???" w części A)
// ============================================================================

static_assert(std::variant_size_v<Field> == 3, "Field ma miec trzy alternatywy");

int main() {
    section("CZESC A: przewidywanie", [] {
        // Wpisz w miejsce "???": numer alternatywy (0, 1, 2) albo true / false.
        Field p;
        check("p.index() po: Field p;", std::to_string(p.index()), "???");
        p = 42;
        check("p.index() po: p = 42;", std::to_string(p.index()), "???");
        p = 2.5;
        check("p.index() po: p = 2.5;", std::to_string(p.index()), "???");
        p = std::string("abc");
        check("p.index() po: p = std::string(\"abc\");", std::to_string(p.index()), "???");
        p.emplace<int>(7);
        check("p.index() po: p.emplace<int>(7);", std::to_string(p.index()), "???");

        Field a = 1;
        Field b = 1.0;
        Field c = std::string("z");
        check("a == b", yes_no(a == b), "???");
        check("a < b", yes_no(a < b), "???");
        check("c < a", yes_no(c < a), "???");
        check("std::holds_alternative<double>(b)", yes_no(std::holds_alternative<double>(b)), "???");
        check("std::get_if<int>(&b) == nullptr", yes_no(std::get_if<int>(&b) == nullptr), "???");
        });

    section("CZESC B: odczyt wartosci", [] {
        CHECK(kind(Field{ std::string("x") }) == "tekst");
        CHECK(kind(Field{ 5 }) == "calkowita");
        CHECK(kind(Field{ 5.5 }) == "rzeczywista");

        CHECK(is_number(Field{ 5 }));
        CHECK(is_number(Field{ 5.5 }));
        CHECK(!is_number(Field{ std::string("5") }));

        CHECK(int_or(Field{ 7 }, -1) == 7);
        CHECK(int_or(Field{ 0 }, 99) == 0);
        CHECK(int_or(Field{ 2.5 }, -1) == -1);
        CHECK(int_or(Field{ std::string("7") }, -1) == -1);

        CHECK(text_or_none(Field{ std::string("abc") }) == "abc");
        CHECK(text_or_none(Field{ 5 }) == "(brak tekstu)");
        CHECK(text_or_none(Field{ 2.5 }) == "(brak tekstu)");
        CHECK(text_or_none(Field{}) == "");   // domyślnie: pusty tekst
        });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
