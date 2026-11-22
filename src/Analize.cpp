#include "Analize.h"

#include <deque>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <list>
#include <string>
#include <vector>

#include "Failai.h"
#include "Generatorius.h"
#include "Ivestis.h"
#include "Laikmatis.h"
#include "Skirstymas.h"

namespace {
struct Rezultatas {
    std::size_t kiekis = 0;
    std::string konteineris;
    double kurimas = -1;  // -1: failas nebuvo kuriamas
    double skaitymas = 0;
    double skirstymas = 0;
    double isvedimas = 0;
};

// Vieno konteinerio tipo testas: nuskaitymas, skirstymas, isvedimas (vidurkis per kartus)
template <class Konteineris>
void testuoti(Rezultatas& r, const std::string& nr, int kartai) {
    const std::string failas = "studentai" + nr + ".txt";
    for (int k = 0; k < kartai; ++k) {
        Laikmatis t;
        Konteineris studentai;
        skaitytiFaila(failas, studentai);
        double skaitymas = t.sekundes();

        t.is_naujo();
        Konteineris vargsiukai, kietiakai;
        skirstyti(studentai, vargsiukai, kietiakai);
        double skirstymas = t.sekundes();

        t.is_naujo();
        rasytiFaila("vargsiukai" + nr + ".txt", vargsiukai);
        rasytiFaila("kietiakai" + nr + ".txt", kietiakai);
        double isvedimas = t.sekundes();

        std::cout << std::left << std::setw(8) << r.konteineris << "[" << k + 1
                  << "] nuskaitymas " << skaitymas << " s, skirstymas " << skirstymas
                  << " s, isvedimas " << isvedimas << " s  (vargsiuku: " << vargsiukai.size()
                  << ", kietiaku: " << kietiakai.size() << ")\n";
        r.skaitymas += skaitymas / kartai;
        r.skirstymas += skirstymas / kartai;
        r.isvedimas += isvedimas / kartai;
    }
}

void spausdintiRezultatus(const std::vector<Rezultatas>& rez) {
    std::cout << '\n'
              << std::left << std::setw(11) << "Irasu" << std::setw(8) << "Kont." << std::right
              << std::setw(11) << "Kurimas" << std::setw(14) << "Nuskaitymas" << std::setw(13)
              << "Skirstymas" << std::setw(12) << "Isvedimas" << std::setw(16)
              << "Viso (be kur.)" << '\n'
              << std::string(85, '-') << '\n'
              << std::fixed << std::setprecision(4);
    for (const auto& r : rez) {
        std::cout << std::left << std::setw(11) << r.kiekis << std::setw(8) << r.konteineris
                  << std::right << std::setw(11);
        if (r.kurimas < 0) std::cout << "-";
        else std::cout << r.kurimas;
        std::cout << std::setw(14) << r.skaitymas << std::setw(13) << r.skirstymas
                  << std::setw(12) << r.isvedimas << std::setw(16)
                  << r.skaitymas + r.skirstymas + r.isvedimas << '\n';
    }
    std::cout << "(laikai sekundemis)\n";
}
}  // namespace

void spartosAnalize() {
    std::cout << "Didziausias testuojamas failas:\n";
    for (std::size_t i = 0; i < std::size(TESTO_DYDZIAI); ++i)
        std::cout << "  " << i + 1 << " - " << TESTO_DYDZIAI[i] << " irasu\n";
    int iki = ivestiSkaiciu("Pasirinkimas: ", 1, static_cast<int>(std::size(TESTO_DYDZIAI)));
    int konteineris = ivestiSkaiciu(
        "Konteineris: 1 - std::vector, 2 - std::list, 3 - std::deque, 4 - visi trys: ", 1, 4);
    bool generuoti = klaustiTaipNe(
        "Generuoti failus is naujo (neegzistuojantys bus sukurti bet kuriuo atveju)?");
    int kartai = ivestiSkaiciu("Kiek kartu kartoti kiekviena testa (rezultatas - vidurkis)? ", 1, 10);

    std::vector<Rezultatas> rezultatai;
    std::cout << std::fixed << std::setprecision(4);
    for (int d = 0; d < iki; ++d) {
        const std::size_t kiekis = TESTO_DYDZIAI[d];
        const std::string nr = std::to_string(kiekis);
        const std::string failas = "studentai" + nr + ".txt";
        std::cout << "\n--- " << failas << " ---\n";

        double kurimas = -1;
        if (generuoti || !std::filesystem::exists(failas)) {
            Laikmatis t;
            generuotiFaila(failas, kiekis, TESTO_ND_KIEKIS);
            kurimas = t.sekundes();
            std::cout << "Failo kurimas: " << kurimas << " s\n";
        }

        auto paleisti = [&](const char* pavadinimas, auto testas) {
            Rezultatas r;
            r.kiekis = kiekis;
            r.konteineris = pavadinimas;
            r.kurimas = kurimas;
            testas(r);
            rezultatai.push_back(r);
        };
        if (konteineris == 1 || konteineris == 4)
            paleisti("vector", [&](Rezultatas& r) { testuoti<std::vector<Studentas>>(r, nr, kartai); });
        if (konteineris == 2 || konteineris == 4)
            paleisti("list", [&](Rezultatas& r) { testuoti<std::list<Studentas>>(r, nr, kartai); });
        if (konteineris == 3 || konteineris == 4)
            paleisti("deque", [&](Rezultatas& r) { testuoti<std::deque<Studentas>>(r, nr, kartai); });
    }
    spausdintiRezultatus(rezultatai);
}
