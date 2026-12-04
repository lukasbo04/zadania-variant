// ============================================================================
//  ZADANIE 4: Zamówienie w sklepie internetowym                [praktyczne]
// ============================================================================
//
//  OPIS
//    Zamówienie przechodzi przez stany: nowe, opłacone, wysłane, dostarczone
//    albo anulowane (w kodzie: New, Paid, Shipped, Delivered, Cancelled).
//    Każdy stan to osobna struktura, która trzyma tylko te dane, które mają
//    w nim sens (np. numer przesyłki istnieje dopiero w stanie "wysłane").
//    Zmiany stanu wywołują zdarzenia: wpłata (Payment), wysyłka (Dispatch),
//    odbiór (Receipt), anulowanie (Cancellation). Stany i zdarzenia to dwa
//    osobne warianty:
//
//        using State = std::variant<New, Paid, Shipped,
//                                   Delivered, Cancelled>;
//        using Event = std::variant<Payment, Dispatch, Receipt, Cancellation>;
//
//  CO ROBISZ
//    a) handle        nowy stan po jednym zdarzeniu,
//    b) describe      stan zapisany tekstem,
//    c) is_final      czy ze stanu nie da się już nigdzie przejść,
//    d) process       obsługa listy zdarzeń z dziennikiem zmian stanu.
//
//  JAK SPRAWDZIĆ
//    Skompiluj i uruchom program. [OK] = test zaliczony, [BLAD] = do poprawy.
//    Zadanie jest skończone, gdy program wypisze "Wszystko OK." (kod 0).
//
//  Pełna treść: zadania.md, zadanie 4.
// ============================================================================

#include <cstddef>
#include <exception>
#include <iostream>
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
//  GOTOWE: stany zamówienia
// ----------------------------------------------------------------------------
struct New { std::string customer; int amount_due; };   // kwota w zł
struct Paid { std::string customer; };
struct Shipped { std::string customer; std::string tracking_number; };
struct Delivered { std::string customer; };
struct Cancelled { std::string reason; };
using State = std::variant<New, Paid, Shipped, Delivered, Cancelled>;
//                         0    1     2        3          4

// ----------------------------------------------------------------------------
//  GOTOWE: zdarzenia
// ----------------------------------------------------------------------------
struct Payment { int amount; };
struct Dispatch { std::string number; };
struct Receipt {};
struct Cancellation { std::string reason; };
using Event = std::variant<Payment, Dispatch, Receipt, Cancellation>;

// ----------------------------------------------------------------------------
//  a) handle
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć nowy stan po zdarzeniu. Reguły przejść:
//
//    +----------+--------------------------------+------------------------------+
//    | stan     | zdarzenie                      | nowy stan                    |
//    +----------+--------------------------------+------------------------------+
//    | New      | Payment (amount == amount_due) | Paid (ten sam klient)        |
//    | New      | Cancellation                   | Cancelled (powód ze zdarz.)  |
//    | Paid     | Dispatch                       | Shipped (klient, numer)      |
//    | Paid     | Cancellation                   | Cancelled (powód ze zdarz.)  |
//    | Shipped  | Receipt                        | Delivered (ten sam klient)   |
//    +----------+--------------------------------+------------------------------+
//
//    Każda para stan + zdarzenie, której nie ma w tabeli, NIE zmienia stanu:
//    zwróć wtedy ten sam stan razem z jego danymi. Dotyczy to m.in. wpłaty
//    o złej kwocie, anulowania zamówienia wysłanego oraz wszystkich zdarzeń
//    w stanach końcowych (Delivered, Cancelled).
//
//  UŻYJ:        std::visit po STANIE oraz std::get_if po ZDARZENIU
State handle(const State& state, const Event& event) {
    (void)state;
    (void)event;
    return State{};
}

// ----------------------------------------------------------------------------
//  b) describe
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć opis stanu:
//
//                 New        ->  "nowe, do zaplaty 120 zl"
//                 Paid       ->  "oplacone"
//                 Shipped    ->  "wyslane, przesylka PL123"
//                 Delivered  ->  "dostarczone"
//                 Cancelled  ->  "anulowane: brak towaru"
//
//  UŻYJ:        std::visit z overloaded{...}
std::string describe(const State& state) {
    (void)state;
    return "TODO";
}

// ----------------------------------------------------------------------------
//  c) is_final
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć true dla stanów końcowych: Delivered i Cancelled.
//  UŻYJ:        std::holds_alternative
bool is_final(const State& state) {
    (void)state;
    return false;
}

// ----------------------------------------------------------------------------
//  d) process
// ----------------------------------------------------------------------------
//  ZADANIE:     Obsłuż zdarzenia po kolei, zaczynając od podanego stanu,
//               i zwróć stan końcowy. Za każdym razem, gdy zdarzenie ZMIENIA
//               RODZAJ stanu (index() przed i po jest różny), dopisz na końcu
//               `journal` wiersz:
//
//                   describe(old_state) + " -> " + describe(new_state)
//
//               Zdarzenia zignorowane (rodzaj stanu bez zmian) nie trafiają
//               do dziennika. Wiersze już obecne w dzienniku zostają.
//  UŻYJ:        handle, describe, index(), push_back
State process(State state, const std::vector<Event>& events,
    std::vector<std::string>& journal) {
    (void)state;
    (void)events;
    (void)journal;
    return State{};
}

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
// ============================================================================

int main() {
    section("a) handle: przejscia", [] {
        const State new_order = New{ "Ada", 120 };
        const State paid = Paid{ "Ada" };
        const State shipped = Shipped{ "Ada", "PL123" };

        // New
        const State s1 = handle(new_order, Payment{ 120 });
        CHECK(std::holds_alternative<Paid>(s1) && std::get<Paid>(s1).customer == "Ada");
        const State s2 = handle(new_order, Cancellation{ "zmiana zdania" });
        CHECK(std::holds_alternative<Cancelled>(s2) && std::get<Cancelled>(s2).reason == "zmiana zdania");

        // Paid
        const State s3 = handle(paid, Dispatch{ "PL123" });
        CHECK(std::holds_alternative<Shipped>(s3));
        CHECK(std::get_if<Shipped>(&s3) && std::get<Shipped>(s3).customer == "Ada"
            && std::get<Shipped>(s3).tracking_number == "PL123");
        const State s4 = handle(paid, Cancellation{ "brak towaru" });
        CHECK(std::holds_alternative<Cancelled>(s4) && std::get<Cancelled>(s4).reason == "brak towaru");

        // Shipped
        const State s5 = handle(shipped, Receipt{});
        CHECK(std::holds_alternative<Delivered>(s5) && std::get<Delivered>(s5).customer == "Ada");

        // Zdarzenia ignorowane zachowują nie tylko rodzaj stanu, ale i jego dane.
        const State s6 = handle(new_order, Payment{ 50 });
        CHECK(std::holds_alternative<New>(s6) && std::get<New>(s6).amount_due == 120
            && std::get<New>(s6).customer == "Ada");
        const State s7 = handle(shipped, Cancellation{ "za pozno" });
        CHECK(std::holds_alternative<Shipped>(s7) && std::get<Shipped>(s7).tracking_number == "PL123");
        });

    section("a) handle: wszystkie 25 par stan + zdarzenie", [] {
        const std::vector<State> states = {
            New{ "Ada", 120 }, Paid{ "Ada" }, Shipped{ "Ada", "PL123" },
            Delivered{ "Ada" }, Cancelled{ "brak towaru" },
        };
        const std::vector<Event> events = {
            Payment{ 120 },      // zgodna z amount_due
            Payment{ 50 },       // niezgodna
            Dispatch{ "PL999" },
            Receipt{},
            Cancellation{ "powod" },
        };
        // Oczekiwany index() nowego stanu: wiersz = stan, kolumna = zdarzenie.
        const std::size_t expected[5][5] = {
            // Payment ok, Payment zla, Dispatch, Receipt, Cancellation
            { 1, 0, 0, 0, 4 },   // New
            { 1, 1, 2, 1, 4 },   // Paid
            { 2, 2, 2, 3, 2 },   // Shipped
            { 3, 3, 3, 3, 3 },   // Delivered
            { 4, 4, 4, 4, 4 },   // Cancelled
        };
        int wrong = 0;
        for (std::size_t i = 0; i < states.size(); ++i) {
            for (std::size_t j = 0; j < events.size(); ++j) {
                if (handle(states[i], events[j]).index() != expected[i][j]) {
                    std::cout << "  zla para: stan " << i << ", zdarzenie " << j << '\n';
                    ++wrong;
                }
            }
        }
        CHECK(wrong == 0);
        });

    section("b) describe", [] {
        CHECK(describe(New{ "Ada", 120 }) == "nowe, do zaplaty 120 zl");
        CHECK(describe(Paid{ "Ada" }) == "oplacone");
        CHECK(describe(Shipped{ "Ada", "PL123" }) == "wyslane, przesylka PL123");
        CHECK(describe(Delivered{ "Ada" }) == "dostarczone");
        CHECK(describe(Cancelled{ "brak towaru" }) == "anulowane: brak towaru");
        });

    section("c) is_final", [] {
        CHECK(!is_final(New{ "Ada", 1 }));
        CHECK(!is_final(Paid{ "Ada" }));
        CHECK(!is_final(Shipped{ "Ada", "PL1" }));
        CHECK(is_final(Delivered{ "Ada" }));
        CHECK(is_final(Cancelled{ "x" }));
        });

    section("d) process: zamowienie dostarczone", [] {
        std::vector<std::string> journal;
        const std::vector<Event> events = {
            Payment{ 50 },              // zla kwota: ignorowana
            Payment{ 120 },             // New -> Paid
            Receipt{},                  // Paid + Receipt: ignorowane
            Dispatch{ "PL123" },        // Paid -> Shipped
            Cancellation{ "za pozno" }, // Shipped + Cancellation: ignorowane
            Receipt{},                  // Shipped -> Delivered
            Dispatch{ "PL777" },        // stan koncowy: ignorowane
        };
        const State result = process(New{ "Ada", 120 }, events, journal);

        CHECK(std::holds_alternative<Delivered>(result));
        CHECK(is_final(result));
        CHECK(journal.size() == 3);
        CHECK(journal.size() == 3 && journal[0] == "nowe, do zaplaty 120 zl -> oplacone");
        CHECK(journal.size() == 3 && journal[1] == "oplacone -> wyslane, przesylka PL123");
        CHECK(journal.size() == 3 && journal[2] == "wyslane, przesylka PL123 -> dostarczone");

        std::cout << "\nDziennik zamowienia Ady:\n";
        for (const std::string& entry : journal) {
            std::cout << "  " << entry << '\n';
        }
        std::cout << "Stan koncowy: " << describe(result) << '\n';
        });

    section("d) process: zamowienie anulowane", [] {
        std::vector<std::string> journal;
        const std::vector<Event> events = {
            Cancellation{ "brak towaru" },
            Payment{ 80 },              // stan koncowy: ignorowane
            Cancellation{ "drugi raz" }, // stan koncowy: ignorowane
        };
        const State result = process(New{ "Jan", 80 }, events, journal);

        CHECK(describe(result) == "anulowane: brak towaru");
        CHECK(journal.size() == 1);
        CHECK(journal.size() == 1 && journal[0] == "nowe, do zaplaty 80 zl -> anulowane: brak towaru");
        });

    section("d) process: brak zdarzen i dziennik dopisywany", [] {
        std::vector<std::string> journal = { "wpis wczesniejszy" };
        const State unchanged = process(Paid{ "Ewa" }, {}, journal);
        CHECK(std::holds_alternative<Paid>(unchanged));
        CHECK(journal.size() == 1);   // nic nie dopisano, nic nie skasowano

        const State next = process(Paid{ "Ewa" }, { Dispatch{ "PL5" } }, journal);
        CHECK(std::holds_alternative<Shipped>(next));
        CHECK(journal.size() == 2);   // dopisano na końcu
        CHECK(journal.size() == 2 && journal[0] == "wpis wczesniejszy");
        });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
