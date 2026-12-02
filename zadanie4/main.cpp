// ============================================================================
//  ZADANIE 4: Zamówienie w sklepie internetowym                [praktyczne]
// ============================================================================
//
//  OPIS
//    Zamówienie przechodzi przez stany: nowe, opłacone, wysłane, dostarczone
//    albo anulowane. Każdy stan to osobna struktura, która trzyma tylko te
//    dane, które mają w nim sens (np. numer przesyłki istnieje dopiero
//    w stanie "wysłane"). Zmiany stanu wywołują zdarzenia: wpłata, wysyłka,
//    odbiór, anulowanie. Stany i zdarzenia to dwa osobne warianty:
//
//        using Stan      = std::variant<Nowe, Oplacone, Wyslane,
//                                       Dostarczone, Anulowane>;
//        using Zdarzenie = std::variant<Wplata, Wysylka, Odbior, Anulowanie>;
//
//  CO ROBISZ
//    a) obsluz        nowy stan po jednym zdarzeniu,
//    b) opis          stan zapisany tekstem,
//    c) czy_koncowy   czy ze stanu nie da się już nigdzie przejść,
//    d) przetworz     obsługa listy zdarzeń z dziennikiem zmian stanu.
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
struct Nowe { std::string klient; int do_zaplaty; };   // kwota w zł
struct Oplacone { std::string klient; };
struct Wyslane { std::string klient; std::string przesylka; };
struct Dostarczone { std::string klient; };
struct Anulowane { std::string powod; };
using Stan = std::variant<Nowe, Oplacone, Wyslane, Dostarczone, Anulowane>;
//                        0     1         2        3            4

// ----------------------------------------------------------------------------
//  GOTOWE: zdarzenia
// ----------------------------------------------------------------------------
struct Wplata { int kwota; };
struct Wysylka { std::string numer; };
struct Odbior {};
struct Anulowanie { std::string powod; };
using Zdarzenie = std::variant<Wplata, Wysylka, Odbior, Anulowanie>;

// ----------------------------------------------------------------------------
//  a) obsluz
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć nowy stan po zdarzeniu. Reguły przejść:
//
//    +-----------+-----------------------------+-----------------------------+
//    | stan      | zdarzenie                   | nowy stan                   |
//    +-----------+-----------------------------+-----------------------------+
//    | Nowe      | Wplata (kwota == do_zaplaty)| Oplacone (ten sam klient)   |
//    | Nowe      | Anulowanie                  | Anulowane (powód ze zdarz.) |
//    | Oplacone  | Wysylka                     | Wyslane (klient, numer)     |
//    | Oplacone  | Anulowanie                  | Anulowane (powód ze zdarz.) |
//    | Wyslane   | Odbior                      | Dostarczone (ten sam klient)|
//    +-----------+-----------------------------+-----------------------------+
//
//    Każda para stan + zdarzenie, której nie ma w tabeli, NIE zmienia stanu:
//    zwróć wtedy ten sam stan razem z jego danymi. Dotyczy to m.in. wpłaty
//    o złej kwocie, anulowania zamówienia wysłanego oraz wszystkich zdarzeń
//    w stanach końcowych (Dostarczone, Anulowane).
//
//  UŻYJ:        std::visit po STANIE oraz std::get_if po ZDARZENIU
Stan obsluz(const Stan& stan, const Zdarzenie& zdarzenie) {
    (void)stan;
    (void)zdarzenie;
    return Stan{};
}

// ----------------------------------------------------------------------------
//  b) opis
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć opis stanu:
//
//                 Nowe         ->  "nowe, do zaplaty 120 zl"
//                 Oplacone     ->  "oplacone"
//                 Wyslane      ->  "wyslane, przesylka PL123"
//                 Dostarczone  ->  "dostarczone"
//                 Anulowane    ->  "anulowane: brak towaru"
//
//  UŻYJ:        std::visit z overloaded{...}
std::string opis(const Stan& stan) {
    (void)stan;
    return "TODO";
}

// ----------------------------------------------------------------------------
//  c) czy_koncowy
// ----------------------------------------------------------------------------
//  ZADANIE:     Zwróć true dla stanów końcowych: Dostarczone i Anulowane.
//  UŻYJ:        std::holds_alternative
bool czy_koncowy(const Stan& stan) {
    (void)stan;
    return false;
}

// ----------------------------------------------------------------------------
//  d) przetworz
// ----------------------------------------------------------------------------
//  ZADANIE:     Obsłuż zdarzenia po kolei, zaczynając od podanego stanu,
//               i zwróć stan końcowy. Za każdym razem, gdy zdarzenie ZMIENIA
//               RODZAJ stanu (index() przed i po jest różny), dopisz na końcu
//               `dziennika` wiersz:
//
//                   opis(stary) + " -> " + opis(nowy)
//
//               Zdarzenia zignorowane (rodzaj stanu bez zmian) nie trafiają
//               do dziennika. Wiersze już obecne w dzienniku zostają.
//  UŻYJ:        obsluz, opis, index(), push_back
Stan przetworz(Stan stan, const std::vector<Zdarzenie>& zdarzenia,
    std::vector<std::string>& dziennik) {
    (void)stan;
    (void)zdarzenia;
    (void)dziennik;
    return Stan{};
}

// ============================================================================
//  TESTY: nie zmieniaj kodu poniżej
// ============================================================================

int main() {
    section("a) obsluz: przejscia", [] {
        const Stan nowe = Nowe{ "Ada", 120 };
        const Stan oplacone = Oplacone{ "Ada" };
        const Stan wyslane = Wyslane{ "Ada", "PL123" };

        // Nowe
        const Stan s1 = obsluz(nowe, Wplata{ 120 });
        CHECK(std::holds_alternative<Oplacone>(s1) && std::get<Oplacone>(s1).klient == "Ada");
        const Stan s2 = obsluz(nowe, Anulowanie{ "zmiana zdania" });
        CHECK(std::holds_alternative<Anulowane>(s2) && std::get<Anulowane>(s2).powod == "zmiana zdania");

        // Oplacone
        const Stan s3 = obsluz(oplacone, Wysylka{ "PL123" });
        CHECK(std::holds_alternative<Wyslane>(s3));
        CHECK(std::get_if<Wyslane>(&s3) && std::get<Wyslane>(s3).klient == "Ada"
            && std::get<Wyslane>(s3).przesylka == "PL123");
        const Stan s4 = obsluz(oplacone, Anulowanie{ "brak towaru" });
        CHECK(std::holds_alternative<Anulowane>(s4) && std::get<Anulowane>(s4).powod == "brak towaru");

        // Wyslane
        const Stan s5 = obsluz(wyslane, Odbior{});
        CHECK(std::holds_alternative<Dostarczone>(s5) && std::get<Dostarczone>(s5).klient == "Ada");

        // Zdarzenia ignorowane zachowują nie tylko rodzaj stanu, ale i jego dane.
        const Stan s6 = obsluz(nowe, Wplata{ 50 });
        CHECK(std::holds_alternative<Nowe>(s6) && std::get<Nowe>(s6).do_zaplaty == 120
            && std::get<Nowe>(s6).klient == "Ada");
        const Stan s7 = obsluz(wyslane, Anulowanie{ "za pozno" });
        CHECK(std::holds_alternative<Wyslane>(s7) && std::get<Wyslane>(s7).przesylka == "PL123");
        });

    section("a) obsluz: wszystkie 25 par stan + zdarzenie", [] {
        const std::vector<Stan> stany = {
            Nowe{ "Ada", 120 }, Oplacone{ "Ada" }, Wyslane{ "Ada", "PL123" },
            Dostarczone{ "Ada" }, Anulowane{ "brak towaru" },
        };
        const std::vector<Zdarzenie> zdarzenia = {
            Wplata{ 120 },      // zgodna z do_zaplaty
            Wplata{ 50 },       // niezgodna
            Wysylka{ "PL999" },
            Odbior{},
            Anulowanie{ "powod" },
        };
        // Oczekiwany index() nowego stanu: wiersz = stan, kolumna = zdarzenie.
        const std::size_t oczekiwane[5][5] = {
            // Wplata ok, Wplata zla, Wysylka, Odbior, Anulowanie
            { 1, 0, 0, 0, 4 },   // Nowe
            { 1, 1, 2, 1, 4 },   // Oplacone
            { 2, 2, 2, 3, 2 },   // Wyslane
            { 3, 3, 3, 3, 3 },   // Dostarczone
            { 4, 4, 4, 4, 4 },   // Anulowane
        };
        int zle = 0;
        for (std::size_t i = 0; i < stany.size(); ++i) {
            for (std::size_t j = 0; j < zdarzenia.size(); ++j) {
                if (obsluz(stany[i], zdarzenia[j]).index() != oczekiwane[i][j]) {
                    std::cout << "  zla para: stan " << i << ", zdarzenie " << j << '\n';
                    ++zle;
                }
            }
        }
        CHECK(zle == 0);
        });

    section("b) opis", [] {
        CHECK(opis(Nowe{ "Ada", 120 }) == "nowe, do zaplaty 120 zl");
        CHECK(opis(Oplacone{ "Ada" }) == "oplacone");
        CHECK(opis(Wyslane{ "Ada", "PL123" }) == "wyslane, przesylka PL123");
        CHECK(opis(Dostarczone{ "Ada" }) == "dostarczone");
        CHECK(opis(Anulowane{ "brak towaru" }) == "anulowane: brak towaru");
        });

    section("c) czy_koncowy", [] {
        CHECK(!czy_koncowy(Nowe{ "Ada", 1 }));
        CHECK(!czy_koncowy(Oplacone{ "Ada" }));
        CHECK(!czy_koncowy(Wyslane{ "Ada", "PL1" }));
        CHECK(czy_koncowy(Dostarczone{ "Ada" }));
        CHECK(czy_koncowy(Anulowane{ "x" }));
        });

    section("d) przetworz: zamowienie dostarczone", [] {
        std::vector<std::string> dziennik;
        const std::vector<Zdarzenie> zdarzenia = {
            Wplata{ 50 },              // zla kwota: ignorowana
            Wplata{ 120 },             // Nowe -> Oplacone
            Odbior{},                // Oplacone + Odbior: ignorowane
            Wysylka{ "PL123" },        // Oplacone -> Wyslane
            Anulowanie{ "za pozno" },  // Wyslane + Anulowanie: ignorowane
            Odbior{},                // Wyslane -> Dostarczone
            Wysylka{ "PL777" },        // stan koncowy: ignorowane
        };
        const Stan wynik = przetworz(Nowe{ "Ada", 120 }, zdarzenia, dziennik);

        CHECK(std::holds_alternative<Dostarczone>(wynik));
        CHECK(czy_koncowy(wynik));
        CHECK(dziennik.size() == 3);
        CHECK(dziennik.size() == 3 && dziennik[0] == "nowe, do zaplaty 120 zl -> oplacone");
        CHECK(dziennik.size() == 3 && dziennik[1] == "oplacone -> wyslane, przesylka PL123");
        CHECK(dziennik.size() == 3 && dziennik[2] == "wyslane, przesylka PL123 -> dostarczone");

        std::cout << "\nDziennik zamowienia Ady:\n";
        for (const std::string& wiersz : dziennik) {
            std::cout << "  " << wiersz << '\n';
        }
        std::cout << "Stan koncowy: " << opis(wynik) << '\n';
        });

    section("d) przetworz: zamowienie anulowane", [] {
        std::vector<std::string> dziennik;
        const std::vector<Zdarzenie> zdarzenia = {
            Anulowanie{ "brak towaru" },
            Wplata{ 80 },              // stan koncowy: ignorowane
            Anulowanie{ "drugi raz" }, // stan koncowy: ignorowane
        };
        const Stan wynik = przetworz(Nowe{ "Jan", 80 }, zdarzenia, dziennik);

        CHECK(opis(wynik) == "anulowane: brak towaru");
        CHECK(dziennik.size() == 1);
        CHECK(dziennik.size() == 1 && dziennik[0] == "nowe, do zaplaty 80 zl -> anulowane: brak towaru");
        });

    section("d) przetworz: brak zdarzen i dziennik dopisywany", [] {
        std::vector<std::string> dziennik = { "wpis wczesniejszy" };
        const Stan bez_zmian = przetworz(Oplacone{ "Ewa" }, {}, dziennik);
        CHECK(std::holds_alternative<Oplacone>(bez_zmian));
        CHECK(dziennik.size() == 1);   // nic nie dopisano, nic nie skasowano

        const Stan dalej = przetworz(Oplacone{ "Ewa" }, { Wysylka{ "PL5" } }, dziennik);
        CHECK(std::holds_alternative<Wyslane>(dalej));
        CHECK(dziennik.size() == 2);   // dopisano na końcu
        CHECK(dziennik.size() == 2 && dziennik[0] == "wpis wczesniejszy");
        });

    std::cout << (failures == 0 ? "\nWszystko OK.\n" : "\nSa bledy - popraw kod.\n");
    return failures == 0 ? 0 : 1;
}
