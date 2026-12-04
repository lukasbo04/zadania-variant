// ============================================================================
//  ZADANIE 2: Gniazdo sesji (std::monostate i emplace)         [najprostsze]
// ============================================================================
//
//  OPIS
//    Aplikacja trzyma w jednym "gnieździe" informację, czy ktoś jest
//    zalogowany. Session nie ma konstruktora domyślnego, więc gniazdo zaczyna
//    jako std::monostate, czyli "pusta" alternatywa:
//
//        using Slot = std::variant<std::monostate, Session>;
//                                  numer 0         1
//
//  CO ROBISZ
//    CZĘŚĆ A  Przewidywanie: wpisujesz odpowiedzi w miejsce "???" (w main).
//    CZĘŚĆ B  Uzupełniasz pięć funkcji: log_in, log_out, is_logged_in,
//             current_user, change_username.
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

struct Session {
    explicit Session(std::string u) : username(std::move(u)) {}
    std::string username;
};

// Session nie ma konstruktora domyślnego, więc na pierwszym miejscu stoi
// std::monostate. Dzięki temu cały wariant da się utworzyć bez argumentów.
using Slot = std::variant<std::monostate, Session>;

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
//  B1. log_in
// ............................................................................
//  ZADANIE:     Zapisz w gnieździe nową Sesję użytkownika. Jeśli ktoś był
//               już zalogowany, jego sesja zostaje zastąpiona.
//  UŻYJ:        g.emplace<Session>(...)
void log_in(Slot& g, const std::string& username) {
    (void)g;
    (void)username;
}

// ............................................................................
//  B2. log_out
// ............................................................................
//  ZADANIE:     Gniazdo ma wrócić do stanu "nikt nie jest zalogowany".
void log_out(Slot& g) {
    (void)g;
}

// ............................................................................
//  B3. is_logged_in
// ............................................................................
//  ZADANIE:     Zwróć true, gdy w gnieździe jest Session.
//  UŻYJ:        std::holds_alternative<Session>(g)
bool is_logged_in(const Slot& g) {
    (void)g;
    return false;
}

// ............................................................................
//  B4. current_user
// ............................................................................
//  ZADANIE:     Zwróć nazwę zalogowanego użytkownika albo "nikt".
//  UŻYJ:        std::get_if<Session>(&g)
std::string current_user(const Slot& g) {
    (void)g;
    return "TODO";
}

// ............................................................................
//  B5. change_username
// ............................................................................
//  ZADANIE:     Jeśli ktoś jest zalogowany, zmień nazwę użytkownika w
//               ISTNIEJĄCEJ sesji na `new_username` i zwróć true. W przeciwnym
//               razie nic nie zmieniaj (gniazdo ma zostać puste) i zwróć
//               false. Nie twórz nowej sesji.
//  UŻYJ:        std::get_if<Session>(&g)
bool change_username(Slot& g, const std::string& new_username) {
    (void)g;
    (void)new_username;
    return false;
}

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
//  (jedyny wyjątek: odpowiedzi "???" w części A)
// ============================================================================

static_assert(std::is_default_constructible_v<Slot>,
    "Slot (z monostate) ma domyslny konstruktor");
static_assert(!std::is_default_constructible_v<std::variant<Session>>,
    "variant<Session> bez monostate nie ma domyslnego konstruktora");

int main() {
    section("CZESC A: przewidywanie", [] {
        // Wpisz w miejsce "???": numer alternatywy, true / false albo tekst.
        Slot g;
        check("g.index() po: Slot g;",
            std::to_string(g.index()), "???");
        check("std::holds_alternative<std::monostate>(g)",
            yes_no(std::holds_alternative<std::monostate>(g)), "???");

        g.emplace<Session>("ada");
        check("g.index() po: g.emplace<Session>(\"ada\");",
            std::to_string(g.index()), "???");

        Slot copy = g;
        std::get<Session>(copy).username = "jan";
        check("std::get<Session>(g).username po zmianie kopii",
            std::get<Session>(g).username, "???");

        g.swap(copy);
        check("std::get<Session>(g).username po g.swap(copy)",
            std::get<Session>(g).username, "???");
        check("std::get<Session>(copy).username po g.swap(copy)",
            std::get<Session>(copy).username, "???");

        g = std::monostate{};
        check("g.index() po: g = std::monostate{};",
            std::to_string(g.index()), "???");
        });

    section("CZESC B: funkcje", [] {
        Slot g;
        CHECK(g.index() == 0);
        CHECK(!is_logged_in(g));
        CHECK(current_user(g) == "nikt");
        CHECK(!change_username(g, "x"));
        CHECK(g.index() == 0);          // change_username nie tworzy sesji

        log_in(g, "ada");
        CHECK(g.index() == 1);
        CHECK(is_logged_in(g));
        CHECK(current_user(g) == "ada");

        log_in(g, "jan");              // zastępuje poprzednią sesję
        CHECK(current_user(g) == "jan");

        CHECK(change_username(g, "ewa"));
        CHECK(current_user(g) == "ewa");
        CHECK(g.index() == 1);

        Slot h = g;                  // kopia jest niezależna
        CHECK(change_username(h, "zosia"));
        CHECK(current_user(h) == "zosia");
        CHECK(current_user(g) == "ewa");

        log_out(g);
        CHECK(g.index() == 0);
        CHECK(!is_logged_in(g));
        CHECK(current_user(g) == "nikt");
        CHECK(current_user(h) == "zosia");       // wylogowanie g nie dotyka h
        });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
