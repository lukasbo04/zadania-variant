// ============================================================================
//  ZADANIE 2: Gniazdo sesji (std::monostate i emplace)         [najprostsze]
// ============================================================================
//
//  OPIS
//    Aplikacja trzyma w jednym "gnieździe" informację, czy ktoś jest
//    zalogowany. Sesja nie ma konstruktora domyślnego, więc gniazdo zaczyna
//    jako std::monostate, czyli "pusta" alternatywa:
//
//        using Gniazdo = std::variant<std::monostate, Sesja>;
//                                     numer 0         1
//
//  CO ROBISZ
//    CZĘŚĆ A  Przewidywanie: wpisujesz odpowiedzi w miejsce "???" (w main).
//    CZĘŚĆ B  Uzupełniasz pięć funkcji: zaloguj, wyloguj, czy_zalogowany,
//             kto, zmien_uzytkownika.
//
//  JAK SPRAWDZIĆ
//    Skompiluj i uruchom program. [OK] = test zaliczony, [BLAD] = do poprawy.
//    Zadanie jest skończone, gdy program wypisze "Wszystko OK." (kod 0).
//
//  Pełna treść: zadania.md, zadanie 2.
// ============================================================================

#include <exception>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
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

struct Sesja {
    explicit Sesja(std::string u) : uzytkownik(std::move(u)) {}
    std::string uzytkownik;
};

// Sesja nie ma konstruktora domyślnego, więc na pierwszym miejscu stoi
// std::monostate. Dzięki temu cały wariant da się utworzyć bez argumentów.
using Gniazdo = std::variant<std::monostate, Sesja>;

// ----------------------------------------------------------------------------
//  CZĘŚĆ A: przewidywanie  -->  wpisz odpowiedzi w main(), wiersze z "???"
// ----------------------------------------------------------------------------
//  Zanim skompilujesz program, zastąp każde "???" swoją odpowiedzią:
//    - numerem aktywnej alternatywy (0 albo 1),
//    - słowem true / false,
//    - albo nazwą użytkownika (sam tekst, bez cudzysłowów).

// ----------------------------------------------------------------------------
//  CZĘŚĆ B: funkcje do uzupełnienia
// ----------------------------------------------------------------------------

// ............................................................................
//  B1. zaloguj
// ............................................................................
//  ZADANIE:     Zapisz w gnieździe nową Sesję użytkownika. Jeśli ktoś był
//               już zalogowany, jego sesja zostaje zastąpiona.
//  UŻYJ:        g.emplace<Sesja>(...)
void zaloguj(Gniazdo& g, const std::string& uzytkownik) {
    (void)g;
    (void)uzytkownik;
}

// ............................................................................
//  B2. wyloguj
// ............................................................................
//  ZADANIE:     Gniazdo ma wrócić do stanu "nikt nie jest zalogowany".
void wyloguj(Gniazdo& g) {
    (void)g;
}

// ............................................................................
//  B3. czy_zalogowany
// ............................................................................
//  ZADANIE:     Zwróć true, gdy w gnieździe jest Sesja.
//  UŻYJ:        std::holds_alternative<Sesja>(g)
bool czy_zalogowany(const Gniazdo& g) {
    (void)g;
    return false;
}

// ............................................................................
//  B4. kto
// ............................................................................
//  ZADANIE:     Zwróć nazwę zalogowanego użytkownika albo "nikt".
//  UŻYJ:        std::get_if<Sesja>(&g)
std::string kto(const Gniazdo& g) {
    (void)g;
    return "TODO";
}

// ............................................................................
//  B5. zmien_uzytkownika
// ............................................................................
//  ZADANIE:     Jeśli ktoś jest zalogowany, zmień nazwę użytkownika w
//               ISTNIEJĄCEJ sesji na `nowa` i zwróć true. W przeciwnym
//               razie nic nie zmieniaj (gniazdo ma zostać puste) i zwróć
//               false. Nie twórz nowej sesji.
//  UŻYJ:        std::get_if<Sesja>(&g)
bool zmien_uzytkownika(Gniazdo& g, const std::string& nowa) {
    (void)g;
    (void)nowa;
    return false;
}

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
//  (jedyny wyjątek: odpowiedzi "???" w części A)
// ============================================================================

static_assert(std::is_default_constructible_v<Gniazdo>,
    "Gniazdo (z monostate) ma domyslny konstruktor");
static_assert(!std::is_default_constructible_v<std::variant<Sesja>>,
    "variant<Sesja> bez monostate nie ma domyslnego konstruktora");

int main() {
    section("CZESC A: przewidywanie", [] {
        // Wpisz w miejsce "???": numer alternatywy, true / false albo tekst.
        Gniazdo g;
        check("g.index() po: Gniazdo g;",
            std::to_string(g.index()), "???");
        check("std::holds_alternative<std::monostate>(g)",
            yes_no(std::holds_alternative<std::monostate>(g)), "???");

        g.emplace<Sesja>("ada");
        check("g.index() po: g.emplace<Sesja>(\"ada\");",
            std::to_string(g.index()), "???");

        Gniazdo kopia = g;
        std::get<Sesja>(kopia).uzytkownik = "jan";
        check("std::get<Sesja>(g).uzytkownik po zmianie kopii",
            std::get<Sesja>(g).uzytkownik, "???");

        g.swap(kopia);
        check("std::get<Sesja>(g).uzytkownik po g.swap(kopia)",
            std::get<Sesja>(g).uzytkownik, "???");
        check("std::get<Sesja>(kopia).uzytkownik po g.swap(kopia)",
            std::get<Sesja>(kopia).uzytkownik, "???");

        g = std::monostate{};
        check("g.index() po: g = std::monostate{};",
            std::to_string(g.index()), "???");
        });

    section("CZESC B: funkcje", [] {
        Gniazdo g;
        CHECK(g.index() == 0);
        CHECK(!czy_zalogowany(g));
        CHECK(kto(g) == "nikt");
        CHECK(!zmien_uzytkownika(g, "x"));
        CHECK(g.index() == 0);          // zmien_uzytkownika nie tworzy sesji

        zaloguj(g, "ada");
        CHECK(g.index() == 1);
        CHECK(czy_zalogowany(g));
        CHECK(kto(g) == "ada");

        zaloguj(g, "jan");              // zastępuje poprzednią sesję
        CHECK(kto(g) == "jan");

        CHECK(zmien_uzytkownika(g, "ewa"));
        CHECK(kto(g) == "ewa");
        CHECK(g.index() == 1);

        Gniazdo h = g;                  // kopia jest niezależna
        CHECK(zmien_uzytkownika(h, "zosia"));
        CHECK(kto(h) == "zosia");
        CHECK(kto(g) == "ewa");

        wyloguj(g);
        CHECK(g.index() == 0);
        CHECK(!czy_zalogowany(g));
        CHECK(kto(g) == "nikt");
        CHECK(kto(h) == "zosia");       // wylogowanie g nie dotyka h
        });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
