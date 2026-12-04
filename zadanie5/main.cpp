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
//    struktura Node z wariantem w środku, a dzieci leżą w std::vector<Node>.
//
//    Dlaczego std::vector<Node> kompiluje się, skoro Node w tym miejscu nie
//    jest jeszcze zdefiniowany? Od C++17 szablony std::vector, std::list
//    i std::forward_list (ale nie np. std::map) można zainstancjować dla
//    niekompletnego typu elementu, np. użyć vector<Node> jako typu pola
//    w Sum i Product. Typ elementu musi być jednak kompletny, zanim użyjesz
//    jakiejkolwiek składowej wektora (konstruktora, destruktora, size(),
//    push_back() itd.). Tutaj tak jest: Node jest w pełni zdefiniowany,
//    zanim jakikolwiek obiekt Sum lub Product zostanie utworzony,
//    skopiowany albo zniszczony.
//
//    Typy i funkcje budujące drzewo (number, variable, sum, product) są
//    gotowe. Przykład: sum({number(1), variable("x")}) to wyrażenie 1 + x.
//
//  CO ROBISZ
//    a) evaluate     wartość wyrażenia dla podanych wartości zmiennych,
//    b) to_text      wyrażenie zapisane tekstem z nawiasami,
//    c) substitute   nowe drzewo, w którym zmienna zastąpiona jest liczbą.
//
//    Wszystkie trzy funkcje piszesz przez std::visit na polu Node::value.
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
#define CHECK_THROWS(ExceptionType, ...)                                      \
    do {                                                                   \
        bool caught = false;                                              \
        try {                                                              \
            (void)(__VA_ARGS__);                                           \
        } catch (const ExceptionType&) {                                      \
            caught = true;                                                \
        } catch (...) {                                                    \
        }                                                                  \
        if (caught) {                                                     \
            std::cout << "[OK]   rzuca " #ExceptionType ": " #__VA_ARGS__ << '\n'; \
        } else {                                                           \
            std::cout << "[BLAD] nie rzuca " #ExceptionType ": " #__VA_ARGS__ << '\n'; \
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
struct Node;                                      // deklaracja wyprzedzająca

struct Sum { std::vector<Node> terms; };
struct Product { std::vector<Node> factors; };

struct Node {
    std::variant<double, std::string, Sum, Product> value;
    //           0       1            2     3
};

// Funkcje budujące drzewo.
Node number(double x) { return Node{ x }; }
Node variable(std::string name) { return Node{ std::move(name) }; }
Node sum(std::vector<Node> children) { return Node{ Sum{ std::move(children) } }; }
Node product(std::vector<Node> children) { return Node{ Product{ std::move(children) } }; }

// Przykład: wyrażenie 1 + x + 2 * y
//   sum({number(1), variable("x"), product({number(2), variable("y")})})

// ----------------------------------------------------------------------------
//  GOTOWE: pomocniki do zapisu tekstowego (przydadzą się w funkcji to_text)
// ----------------------------------------------------------------------------
//  number_to_text(3)    daje "3"
//  number_to_text(2.5)  daje "2.5"
[[maybe_unused]] static std::string number_to_text(double x) {
    std::ostringstream os;
    os << x;
    return os.str();
}

//  join({"a", "b", "c"}, " + ")  daje "a + b + c"
//  join({}, " + ")               daje ""
[[maybe_unused]] static std::string join(const std::vector<std::string>& parts,
    const std::string& separator) {
    std::string result;
    for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) result += separator;
        result += parts[i];
    }
    return result;
}

// ----------------------------------------------------------------------------
//  WSKAZÓWKI OGÓLNE (dla wszystkich trzech funkcji)
// ----------------------------------------------------------------------------
//    - Wizytujesz pole node.value (a nie sam węzeł node):
//          std::visit(overloaded{ ...cztery lambdy... }, node.value);
//    - Cztery lambdy: dla double, dla std::string, dla Sum, dla Product.
//    - Dzieci węzła przetwarzasz, wywołując TĘ SAMĄ funkcję (rekurencja)
//      wewnątrz lambdy. Lambda musi przechwycić pozostałe argumenty funkcji:
//      zapisz ją jako [&](const Sum& s) { ... }.
//    - Wszystkie lambdy w jednym std::visit muszą zwracać ten sam typ.

// ----------------------------------------------------------------------------
//  a) evaluate
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć wartość wyrażenia:
//
//                 liczba   ->  ta liczba
//                 zmienna  ->  jej wartość z mapy `variables`; gdy zmiennej
//                              nie ma w mapie, rzuć std::out_of_range
//                 suma     ->  suma wartości składników (suma pusta = 0)
//                 iloczyn  ->  iloczyn wartości czynników (iloczyn pusty = 1)
//
//  UŻYJ:        std::visit; wszystkie lambdy zwracają double
double evaluate(const Node& node, const std::map<std::string, double>& variables) {
    (void)node;
    (void)variables;
    return -1.0;
}

// ----------------------------------------------------------------------------
//  b) to_text
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć zapis tekstowy wyrażenia:
//
//                 liczba   ->  number_to_text(x)
//                 zmienna  ->  jej nazwa
//                 suma     ->  "(" + składniki połączone przez " + " + ")"
//                 iloczyn  ->  "(" + czynniki połączone przez " * " + ")"
//
//               Przykład:  1 + x + 2 * y  daje  "(1 + x + (2 * y))".
//               Suma albo iloczyn bez dzieci daje "()".
//
//  UŻYJ:        std::visit, join, number_to_text; lambdy zwracają std::string
std::string to_text(const Node& node) {
    (void)node;
    return "TODO";
}

// ----------------------------------------------------------------------------
//  c) substitute
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć NOWE drzewo o tej samej budowie, w którym każda zmienna
//               o nazwie `name` jest zastąpiona liczbą `replacement`.
//               Zmienne o innych nazwach i liczby zostają bez zmian.
//               Drzewo wejściowe `node` ma pozostać nietknięte.
//
//  UŻYJ:        std::visit; wszystkie lambdy zwracają Node ("-> Node");
//               wynik buduj funkcjami number, variable, sum, product
Node substitute(const Node& node, const std::string& name, double replacement) {
    (void)node;
    (void)name;
    (void)replacement;
    return Node{};
}

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
// ============================================================================

int main() {
    using Variables = std::map<std::string, double>;

    section("a) evaluate", [] {
        CHECK(evaluate(number(2.5), {}) == 2.5);
        CHECK(evaluate(variable("x"), { { "x", 4 } }) == 4);
        CHECK(evaluate(sum({ number(1), number(2), number(3.5) }), {}) == 6.5);
        CHECK(evaluate(product({ number(2), number(3), number(4) }), {}) == 24);
        CHECK(evaluate(sum({}), {}) == 0);
        CHECK(evaluate(product({}), {}) == 1);

        // (1 + x + (2 * y)) dla x = 3, y = 4
        const Node e = sum({ number(1), variable("x"), product({ number(2), variable("y") }) });
        CHECK(evaluate(e, { { "x", 3 },{ "y", 4 } }) == 12);
        CHECK(evaluate(e, { { "x", 0 },{ "y", 0 } }) == 1);

        // (((a * 2) + 1) * a) dla a = 3
        const Node g = product({ sum({ product({ variable("a"), number(2) }), number(1) }), variable("a") });
        CHECK(evaluate(g, { { "a", 3 } }) == 21);

        CHECK_THROWS(std::out_of_range, evaluate(variable("brak"), {}));
        CHECK_THROWS(std::out_of_range, evaluate(e, { { "x", 3 } }));   // brakuje y
        });

    section("b) to_text", [] {
        CHECK(to_text(number(3)) == "3");
        CHECK(to_text(number(2.5)) == "2.5");
        CHECK(to_text(variable("x")) == "x");
        CHECK(to_text(sum({ number(1), number(2) })) == "(1 + 2)");
        CHECK(to_text(product({ number(2), number(3), variable("z") })) == "(2 * 3 * z)");
        CHECK(to_text(sum({})) == "()");
        CHECK(to_text(product({})) == "()");

        const Node e = sum({ number(1), variable("x"), product({ number(2), variable("y") }) });
        CHECK(to_text(e) == "(1 + x + (2 * y))");

        const Node g = product({ sum({ product({ variable("a"), number(2) }), number(1) }), variable("a") });
        CHECK(to_text(g) == "(((a * 2) + 1) * a)");
        });

    section("c) substitute", [] {
        const Node e = sum({ number(1), variable("x"), product({ number(2), variable("y") }) });

        const Node p = substitute(e, "x", 3);
        CHECK(to_text(p) == "(1 + 3 + (2 * y))");
        CHECK(evaluate(p, { { "y", 4 } }) == 12);

        // Drzewo wejściowe zostaje nietknięte.
        CHECK(to_text(e) == "(1 + x + (2 * y))");

        // Podstawienie dwóch zmiennych po kolei daje wyrażenie bez zmiennych.
        const Node pp = substitute(p, "y", 4);
        CHECK(to_text(pp) == "(1 + 3 + (2 * 4))");
        CHECK(evaluate(pp, {}) == 12);

        // Inna nazwa: nic się nie zmienia.
        CHECK(to_text(substitute(e, "z", 100)) == "(1 + x + (2 * y))");

        // Liście i wielokrotne wystąpienie zmiennej.
        CHECK(to_text(substitute(variable("x"), "x", 7)) == "7");
        CHECK(to_text(substitute(variable("x"), "y", 7)) == "x");
        CHECK(to_text(substitute(number(5), "x", 7)) == "5");
        const Node g = product({ sum({ product({ variable("a"), number(2) }), number(1) }), variable("a") });
        CHECK(to_text(substitute(g, "a", 3)) == "(((3 * 2) + 1) * 3)");
        CHECK(evaluate(substitute(g, "a", 3), {}) == 21);
        CHECK(to_text(substitute(sum({}), "x", 1)) == "()");
        });

    section("Przyklad: x = 3, y = 4", [] {
        const Node e = sum({ number(1), variable("x"), product({ number(2), variable("y") }) });
        const Variables values = { { "x", 3 },{ "y", 4 } };
        std::cout << "wyrazenie: " << to_text(e) << '\n';
        std::cout << "wartosc:   " << evaluate(e, values) << '\n';
        std::cout << "po x = 3:  " << to_text(substitute(e, "x", 3)) << '\n';
        });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
