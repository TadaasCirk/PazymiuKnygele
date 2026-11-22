#include "Analize.h"

#include <deque>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <list>
#include <string>
#include <type_traits>
#include <vector>

#include "Atmintis.h"
#include "Failai.h"
#include "Generatorius.h"
#include "Ivestis.h"
#include "Laikmatis.h"
#include "Skirstymas.h"

namespace {
constexpr double MB = 1024.0 * 1024.0;

struct Rezultatas {
    std::size_t kiekis = 0;
    std::string konteineris;
    std::string strategija;
    double kurimas = -1;  // -1: failas nebuvo kuriamas
    double skaitymas = 0;
    double skirstymas = 0;
    double isvedimas = 0;
    double konteineriuMB = 0;  // konteineriu atmintis po skirstymo (ivertinimas)
    double procesoMB = 0;      // proceso privati atmintis po skirstymo
};

// Skirstymo strategija: po jos "vargsiukai" ir "kietiakai" konteineriuose turi buti
// atitinkamos grupes (bendras konteineris gali likti pilnas arba tuscias).
template <class Konteineris>
struct Strategija {
    int numeris;
    const char* pavadinimas;
    void (*skirstyti)(Konteineris& studentai, Konteineris& vargsiukai, Konteineris& kietiakai);
    std::size_t maxKiekis;  // didziausias testuojamas irasu kiekis (0 - neribojama)
};

// O(n^2) strategijos testuojamos tik iki tiek irasu (kitaip testas truktu valandas)
constexpr std::size_t KVADRATINES_RIBA = 100'000;

template <class Konteineris>
void strategija1(Konteineris& studentai, Konteineris& vargsiukai, Konteineris& kietiakai) {
    skirstytiKopijuojant(studentai, vargsiukai, kietiakai);
}

// Po 2 ir 3 strategiju kietiakai lieka bendrame konteineryje; swap() - O(1), jis tik
// perduoda konteinerio turini "kietiakai" kintamajam, kad isvedimas butu vienodas.
template <class Konteineris>
void strategija2(Konteineris& studentai, Konteineris& vargsiukai, Konteineris& kietiakai) {
    skirstytiTrinant(studentai, vargsiukai);
    kietiakai.swap(studentai);
}

using Vektorius = std::vector<Studentas>;

template <void (*Skirstyti)(Vektorius&, Vektorius&, Metodas)>
void strategija3(Vektorius& studentai, Vektorius& vargsiukai, Vektorius& kietiakai) {
    Skirstyti(studentai, vargsiukai, Metodas::Vidurkis);
    kietiakai.swap(studentai);
}

// Strategijos, taikomos konkreciam konteinerio tipui
template <class Konteineris>
std::vector<Strategija<Konteineris>> strategijos() {
    constexpr bool sarasas = std::is_same_v<Konteineris, std::list<Studentas>>;
    std::vector<Strategija<Konteineris>> s = {
        {1, "1", strategija1<Konteineris>, 0},
        {2, "2", strategija2<Konteineris>, sarasas ? 0 : KVADRATINES_RIBA}};
    if constexpr (std::is_same_v<Konteineris, Vektorius>) {
        s.push_back({3, "3a", strategija3<skirstytiPartition>, 0});
        s.push_back({3, "3b", strategija3<skirstytiStablePartition>, 0});
        s.push_back({3, "3c", strategija3<skirstytiRemoveIf>, 0});
    }
    return s;
}

// Vieno konteinerio ir strategijos testas (vidurkis per kartus)
template <class Konteineris>
Rezultatas testuoti(std::size_t kiekis, const char* konteineris,
                    const Strategija<Konteineris>& strategija, int kartai) {
    Rezultatas r;
    r.kiekis = kiekis;
    r.konteineris = konteineris;
    r.strategija = strategija.pavadinimas;
    const std::string nr = std::to_string(kiekis);

    for (int k = 0; k < kartai; ++k) {
        Laikmatis t;
        Konteineris studentai;
        skaitytiFaila("studentai" + nr + ".txt", studentai);
        double skaitymas = t.sekundes();

        t.is_naujo();
        Konteineris vargsiukai, kietiakai;
        strategija.skirstyti(studentai, vargsiukai, kietiakai);
        double skirstymas = t.sekundes();

        double konteineriuMB = (konteinerioAtmintis(studentai) + konteinerioAtmintis(vargsiukai) +
                                konteinerioAtmintis(kietiakai)) / MB;
        double procesoMB = procesoAtmintis() / MB;

        t.is_naujo();
        rasytiFaila("vargsiukai" + nr + ".txt", vargsiukai);
        rasytiFaila("kietiakai" + nr + ".txt", kietiakai);
        double isvedimas = t.sekundes();

        std::cout << std::left << std::setw(7) << konteineris << std::setw(5)
                  << strategija.pavadinimas << "[" << k + 1 << "] nuskaitymas " << skaitymas
                  << " s, skirstymas " << skirstymas << " s, isvedimas " << isvedimas
                  << " s, atmintis " << std::setprecision(1) << konteineriuMB << " MB (procesas "
                  << procesoMB << " MB)" << std::setprecision(4) << "  [studentai: "
                  << studentai.size() << ", vargsiuku: " << vargsiukai.size()
                  << ", kietiaku: " << kietiakai.size() << "]\n";
        r.skaitymas += skaitymas / kartai;
        r.skirstymas += skirstymas / kartai;
        r.isvedimas += isvedimas / kartai;
        r.konteineriuMB += konteineriuMB / kartai;
        r.procesoMB += procesoMB / kartai;
    }
    return r;
}

template <class Konteineris>
void testuotiKonteineri(std::vector<Rezultatas>& rezultatai, std::size_t kiekis,
                        const char* pavadinimas, int strategija, int kartai, double kurimas) {
    for (const auto& s : strategijos<Konteineris>()) {
        if (strategija != 0 && s.numeris != strategija) continue;
        if (s.maxKiekis != 0 && kiekis > s.maxKiekis) {
            std::cout << std::left << std::setw(7) << pavadinimas << std::setw(5)
                      << s.pavadinimas << "praleista: O(n^2) trynimas, testuojama tik iki "
                      << s.maxKiekis << " irasu\n";
            continue;
        }
        rezultatai.push_back(testuoti<Konteineris>(kiekis, pavadinimas, s, kartai));
        rezultatai.back().kurimas = kurimas;
    }
}

void spausdintiRezultatus(const std::vector<Rezultatas>& rez) {
    std::cout << '\n'
              << std::left << std::setw(11) << "Irasu" << std::setw(8) << "Kont." << std::setw(6)
              << "Str." << std::right << std::setw(10) << "Kurimas" << std::setw(13)
              << "Nuskaitymas" << std::setw(12) << "Skirstymas" << std::setw(11) << "Isvedimas"
              << std::setw(15) << "Konteineriai" << std::setw(11) << "Procesas" << '\n'
              << std::string(97, '-') << '\n';
    for (const auto& r : rez) {
        std::cout << std::fixed << std::setprecision(4) << std::left << std::setw(11) << r.kiekis
                  << std::setw(8) << r.konteineris << std::setw(6) << r.strategija << std::right
                  << std::setw(10);
        if (r.kurimas < 0) std::cout << "-";
        else std::cout << r.kurimas;
        std::cout << std::setw(13) << r.skaitymas << std::setw(12) << r.skirstymas
                  << std::setw(11) << r.isvedimas << std::setprecision(1) << std::setw(12)
                  << r.konteineriuMB << " MB" << std::setw(8) << r.procesoMB << " MB\n";
    }
    std::cout << "(laikai sekundemis; atmintis matuojama iskart po skirstymo)\n";
}
}  // namespace

void spartosAnalize() {
    std::cout << "Didziausias testuojamas failas:\n";
    for (std::size_t i = 0; i < std::size(TESTO_DYDZIAI); ++i)
        std::cout << "  " << i + 1 << " - " << TESTO_DYDZIAI[i] << " irasu\n";
    int iki = ivestiSkaiciu("Pasirinkimas: ", 1, static_cast<int>(std::size(TESTO_DYDZIAI)));
    int konteineris = ivestiSkaiciu(
        "Konteineris: 1 - std::vector, 2 - std::list, 3 - std::deque, 4 - visi trys: ", 1, 4);
    std::cout << "Skirstymo strategija:\n"
                 "  1 - du nauji konteineriai (bendras konteineris nekeiciamas)\n"
                 "  2 - vienas naujas konteineris, vargsiukai trinami is bendro\n"
                 "  3 - kaip 2, bet su algoritmais (tik std::vector):\n"
                 "      3a - std::partition, 3b - std::stable_partition,\n"
                 "      3c - std::remove_copy_if + std::remove_if\n"
                 "  4 - visos strategijos\n";
    int strategija = ivestiSkaiciu("Pasirinkimas: ", 1, 4);
    if (strategija == 4) strategija = 0;  // 0 - visos
    bool generuoti = klaustiTaipNe(
        "Generuoti failus is naujo (neegzistuojantys bus sukurti bet kuriuo atveju)?");
    int kartai = ivestiSkaiciu("Kiek kartu kartoti kiekviena testa (rezultatas - vidurkis)? ", 1, 10);

    std::vector<Rezultatas> rezultatai;
    std::cout << std::fixed << std::setprecision(4);
    for (int d = 0; d < iki; ++d) {
        const std::size_t kiekis = TESTO_DYDZIAI[d];
        const std::string failas = "studentai" + std::to_string(kiekis) + ".txt";
        std::cout << "\n--- " << failas << " ---\n";

        double kurimas = -1;
        if (generuoti || !std::filesystem::exists(failas)) {
            Laikmatis t;
            generuotiFaila(failas, kiekis, TESTO_ND_KIEKIS);
            kurimas = t.sekundes();
            std::cout << "Failo kurimas: " << kurimas << " s\n";
        }

        if (konteineris == 1 || konteineris == 4)
            testuotiKonteineri<std::vector<Studentas>>(rezultatai, kiekis, "vector", strategija, kartai, kurimas);
        if (konteineris == 2 || konteineris == 4)
            testuotiKonteineri<std::list<Studentas>>(rezultatai, kiekis, "list", strategija, kartai, kurimas);
        if (konteineris == 3 || konteineris == 4)
            testuotiKonteineri<std::deque<Studentas>>(rezultatai, kiekis, "deque", strategija, kartai, kurimas);
    }
    spausdintiRezultatus(rezultatai);
}
