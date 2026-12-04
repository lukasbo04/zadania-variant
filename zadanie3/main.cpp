// ============================================================================
//  ZADANIE 3: Płatności w kasie (std::visit)                    [konkretne]
// ============================================================================
//
//  OPIS
//    Kasa przyjmuje płatności trzech rodzajów. Każdy rodzaj to osobna
//    struktura, a razem tworzą wariant:
//
//        using Payment = std::variant<Cash, Card, Transfer>;
//
//    Napiszesz funkcje, które wywołują właściwy kod dla aktywnej alternatywy
//    przez std::visit, na trzy sposoby: struktura z operator(), lambda
//    generyczna i zestaw lambd sklejony idiomem "overloaded".
//
//  CO ROBISZ
//    CZĘŚĆ A  Wizytor jako struktura: struktura Describe i funkcja describe.
//    CZĘŚĆ B  Lambda generyczna: funkcja amount_of.
//    CZĘŚĆ C  Zestaw lambd (overloaded): funkcja commission.
//    CZĘŚĆ D  Nowy rodzaj płatności (Blik): dopisujesz go do wariantu
//             i naprawiasz to, co przestanie się kompilować.
//
//  JAK SPRAWDZIĆ
//    Skompiluj i uruchom program. [OK] = test zaliczony, [BLAD] = do poprawy.
//    Zadanie jest skończone, gdy program wypisze "Wszystko OK." (kod 0).
//
//  Pełna treść: zadania.md, zadanie 3.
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

// ============================================================================
//  TWOJE ZADANIE
// ============================================================================

// ----------------------------------------------------------------------------
//  GOTOWE: idiom "overloaded"
// ----------------------------------------------------------------------------
//  Skleja kilka lambd w jeden obiekt z wieloma operator(). Przyda się
//  w części C. (Od C++20 deklaracja pod strukturą jest zbędna, w C++17
//  jest potrzebna.)
template <class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

// ----------------------------------------------------------------------------
//  GOTOWE: rodzaje płatności (kwoty w pełnych złotych)
// ----------------------------------------------------------------------------
struct Cash { int amount; };
struct Card { int amount; std::string last_digits; };   // 4 ostatnie cyfry karty
struct Transfer { int amount; std::string account; };      // np. "PL12"

// Czwarty rodzaj. Jest już zdefiniowany, ale jeszcze NIE należy do Payment.
// Dołączysz go w części D.
struct Blik { int amount; int code; };

// TODO (część D): dopisz Blik jako czwartą alternatywę, na końcu listy.
using Payment = std::variant<Cash, Card, Transfer>;

// ----------------------------------------------------------------------------
//  CZĘŚĆ A: wizytor jako struktura
// ----------------------------------------------------------------------------
//  ZADANIE:     Uzupełnij trzy operator() w strukturze Describe oraz funkcję
//               describe, która wywołuje std::visit z obiektem Describe{}.
//               Opis płatności (kwotę zamieniaj na tekst przez std::to_string):
//
//                 Cash                    ->  "gotowka: 50 zl"
//                 Card (końcówka 1234)    ->  "karta ****1234: 50 zl"
//                 Transfer (konto PL12)   ->  "przelew z konta PL12: 50 zl"
struct Describe {
    std::string operator()(const Cash& cash) const {
        (void)cash;
        return "TODO";
    }
    std::string operator()(const Card& card) const {
        (void)card;
        return "TODO";
    }
    std::string operator()(const Transfer& transfer) const {
        (void)transfer;
        return "TODO";
    }
};

std::string describe(const Payment& p) {
    (void)p;
    return "TODO";
}

// ----------------------------------------------------------------------------
//  CZĘŚĆ B: lambda generyczna
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć kwotę płatności. Każdy rodzaj ma pole `amount`, więc
//               jedna lambda generyczna obsłuży wszystkie alternatywy.
//  UŻYJ:        std::visit z lambdą [](const auto& x) { ... }
int amount_of(const Payment& p) {
    (void)p;
    return 0;
}

// ----------------------------------------------------------------------------
//  CZĘŚĆ C: zestaw lambd (overloaded)
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć prowizję kasy w pełnych złotych (dzielenie całkowite):
//
//                 Cash      ->  0
//                 Card      ->  2% kwoty, czyli  amount * 2 / 100
//                 Transfer  ->  1  (stała, niezależnie od kwoty)
//
//  UŻYJ:        std::visit z overloaded{...}: po jednej lambdzie na rodzaj.
int commission(const Payment& p) {
    (void)p;
    return -1;
}

// ----------------------------------------------------------------------------
//  CZĘŚĆ D: nowy rodzaj płatności
// ----------------------------------------------------------------------------
//  KROKI:
//    1. Dopisz Blik na końcu listy w `using Payment = ...` (wyżej).
//    2. Skompiluj program. Kompilator ma się zatrzymać w funkcjach, które
//       nie umieją obsłużyć Blika. Zobacz, które to funkcje, a które
//       skompilowały się bez zmian.
//    3. Uzupełnij brakujące obsługi:
//         describe    ->  Blik daje "blik: 50 zl"
//         commission  ->  Blik daje 1% kwoty, czyli  amount / 100
//    4. Odkomentuj poniższą linię, żeby włączyć testy Blika:
//
// #define ENABLE_BLIK

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
// ============================================================================

#ifdef ENABLE_BLIK
static_assert(std::variant_size_v<Payment> == 4,
    "D) Blik ma byc czwarta alternatywa Payment");
static_assert(std::is_same_v<std::variant_alternative_t<3, Payment>, Blik>,
    "D) Blik ma byc na koncu listy alternatyw");
#endif

int main() {
    section("CZESC A: wizytor jako struktura", [] {
        CHECK(describe(Cash{ 50 }) == "gotowka: 50 zl");
        CHECK(describe(Card{ 120, "1234" }) == "karta ****1234: 120 zl");
        CHECK(describe(Transfer{ 300, "PL12" }) == "przelew z konta PL12: 300 zl");
        Payment p = Card{ 5, "0007" };
        CHECK(describe(p) == "karta ****0007: 5 zl");
        });

    section("CZESC B: lambda generyczna", [] {
        CHECK(amount_of(Cash{ 50 }) == 50);
        CHECK(amount_of(Card{ 120, "1234" }) == 120);
        CHECK(amount_of(Transfer{ 300, "PL12" }) == 300);
        });

    section("CZESC C: overloaded", [] {
        CHECK(commission(Cash{ 500 }) == 0);
        CHECK(commission(Card{ 200, "1234" }) == 4);
        CHECK(commission(Card{ 149, "1234" }) == 2);   // 298 / 100 = 2
        CHECK(commission(Card{ 10, "1234" }) == 0);    // 20 / 100 = 0
        CHECK(commission(Transfer{ 10, "PL12" }) == 1);
        CHECK(commission(Transfer{ 9000, "PL12" }) == 1);
        });

#ifdef ENABLE_BLIK
    section("CZESC D: Blik", [] {
        Payment b = Blik{ 250, 123456 };
        CHECK(b.index() == 3);
        CHECK(describe(b) == "blik: 250 zl");
        CHECK(amount_of(b) == 250);
        CHECK(commission(b) == 2);                    // 250 / 100 = 2
        CHECK(commission(Blik{ 99, 1 }) == 0);
        // Pozostałe rodzaje działają jak przedtem.
        CHECK(commission(Card{ 200, "1234" }) == 4);
        CHECK(describe(Cash{ 50 }) == "gotowka: 50 zl");
        });
#else
    std::cout << "\n== CZESC D: Blik ==\n";
    std::cout << "[BLAD] czesc D niewykonana: dopisz Blik do Payment "
        "i odkomentuj #define ENABLE_BLIK\n";
    ++failures;
#endif

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
