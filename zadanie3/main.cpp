// ============================================================================
//  ZADANIE 3: Płatności w kasie (std::visit)                    [konkretne]
// ============================================================================
//
//  OPIS
//    Kasa przyjmuje płatności trzech rodzajów. Każdy rodzaj to osobna
//    struktura, a razem tworzą wariant:
//
//        using Platnosc = std::variant<Gotowka, Karta, Przelew>;
//
//    Napiszesz funkcje, które wywołują właściwy kod dla aktywnej alternatywy
//    przez std::visit, na trzy sposoby: struktura z operator(), lambda
//    generyczna i zestaw lambd sklejony idiomem "overloaded".
//
//  CO ROBISZ
//    CZĘŚĆ A  Wizytor jako struktura: struktura Opis i funkcja opis.
//    CZĘŚĆ B  Lambda generyczna: funkcja kwota.
//    CZĘŚĆ C  Zestaw lambd (overloaded): funkcja prowizja.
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
struct Gotowka { int kwota; };
struct Karta { int kwota; std::string koncowka; };   // 4 ostatnie cyfry karty
struct Przelew { int kwota; std::string konto; };      // np. "PL12"

// Czwarty rodzaj. Jest już zdefiniowany, ale jeszcze NIE należy do Platnosc.
// Dołączysz go w części D.
struct Blik { int kwota; int kod; };

// TODO (część D): dopisz Blik jako czwartą alternatywę, na końcu listy.
using Platnosc = std::variant<Gotowka, Karta, Przelew>;

// ----------------------------------------------------------------------------
//  CZĘŚĆ A: wizytor jako struktura
// ----------------------------------------------------------------------------
//  ZADANIE:     Uzupełnij trzy operator() w strukturze Opis oraz funkcję
//               opis, która wywołuje std::visit z obiektem Opis{}.
//               Opis płatności (kwotę zamieniaj na tekst przez std::to_string):
//
//                 Gotowka                 ->  "gotowka: 50 zl"
//                 Karta (końcówka 1234)   ->  "karta ****1234: 50 zl"
//                 Przelew (konto PL12)    ->  "przelew z konta PL12: 50 zl"
struct Opis {
    std::string operator()(const Gotowka& g) const {
        (void)g;
        return "TODO";
    }
    std::string operator()(const Karta& k) const {
        (void)k;
        return "TODO";
    }
    std::string operator()(const Przelew& p) const {
        (void)p;
        return "TODO";
    }
};

std::string opis(const Platnosc& p) {
    (void)p;
    return "TODO";
}

// ----------------------------------------------------------------------------
//  CZĘŚĆ B: lambda generyczna
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć kwotę płatności. Każdy rodzaj ma pole `kwota`, więc
//               jedna lambda generyczna obsłuży wszystkie alternatywy.
//  UŻYJ:        std::visit z lambdą [](const auto& x) { ... }
int kwota(const Platnosc& p) {
    (void)p;
    return 0;
}

// ----------------------------------------------------------------------------
//  CZĘŚĆ C: zestaw lambd (overloaded)
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć prowizję kasy w pełnych złotych (dzielenie całkowite):
//
//                 Gotowka  ->  0
//                 Karta    ->  2% kwoty, czyli  kwota * 2 / 100
//                 Przelew  ->  1  (stała, niezależnie od kwoty)
//
//  UŻYJ:        std::visit z overloaded{...}: po jednej lambdzie na rodzaj.
int prowizja(const Platnosc& p) {
    (void)p;
    return -1;
}

// ----------------------------------------------------------------------------
//  CZĘŚĆ D: nowy rodzaj płatności
// ----------------------------------------------------------------------------
//  KROKI:
//    1. Dopisz Blik na końcu listy w `using Platnosc = ...` (wyżej).
//    2. Skompiluj program. Kompilator ma się zatrzymać w funkcjach, które
//       nie umieją obsłużyć Blika. Zobacz, które to funkcje, a które
//       skompilowały się bez zmian.
//    3. Uzupełnij brakujące obsługi:
//         opis      ->  Blik daje "blik: 50 zl"
//         prowizja  ->  Blik daje 1% kwoty, czyli  kwota / 100
//    4. Odkomentuj poniższą linię, żeby włączyć testy Blika:
//
// #define WLACZ_BLIK

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
// ============================================================================

#ifdef WLACZ_BLIK
static_assert(std::variant_size_v<Platnosc> == 4,
    "D) Blik ma byc czwarta alternatywa Platnosc");
static_assert(std::is_same_v<std::variant_alternative_t<3, Platnosc>, Blik>,
    "D) Blik ma byc na koncu listy alternatyw");
#endif

int main() {
    section("CZESC A: wizytor jako struktura", [] {
        CHECK(opis(Gotowka{ 50 }) == "gotowka: 50 zl");
        CHECK(opis(Karta{ 120, "1234" }) == "karta ****1234: 120 zl");
        CHECK(opis(Przelew{ 300, "PL12" }) == "przelew z konta PL12: 300 zl");
        Platnosc p = Karta{ 5, "0007" };
        CHECK(opis(p) == "karta ****0007: 5 zl");
        });

    section("CZESC B: lambda generyczna", [] {
        CHECK(kwota(Gotowka{ 50 }) == 50);
        CHECK(kwota(Karta{ 120, "1234" }) == 120);
        CHECK(kwota(Przelew{ 300, "PL12" }) == 300);
        });

    section("CZESC C: overloaded", [] {
        CHECK(prowizja(Gotowka{ 500 }) == 0);
        CHECK(prowizja(Karta{ 200, "1234" }) == 4);
        CHECK(prowizja(Karta{ 149, "1234" }) == 2);   // 298 / 100 = 2
        CHECK(prowizja(Karta{ 10, "1234" }) == 0);    // 20 / 100 = 0
        CHECK(prowizja(Przelew{ 10, "PL12" }) == 1);
        CHECK(prowizja(Przelew{ 9000, "PL12" }) == 1);
        });

#ifdef WLACZ_BLIK
    section("CZESC D: Blik", [] {
        Platnosc b = Blik{ 250, 123456 };
        CHECK(b.index() == 3);
        CHECK(opis(b) == "blik: 250 zl");
        CHECK(kwota(b) == 250);
        CHECK(prowizja(b) == 2);                    // 250 / 100 = 2
        CHECK(prowizja(Blik{ 99, 1 }) == 0);
        // Pozostałe rodzaje działają jak przedtem.
        CHECK(prowizja(Karta{ 200, "1234" }) == 4);
        CHECK(opis(Gotowka{ 50 }) == "gotowka: 50 zl");
        });
#else
    std::cout << "\n== CZESC D: Blik ==\n";
    std::cout << "[BLAD] czesc D niewykonana: dopisz Blik do Platnosc "
        "i odkomentuj #define WLACZ_BLIK\n";
    ++failures;
#endif

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
