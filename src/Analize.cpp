#include "Analize.h"

#include <filesystem>
#include <iomanip>
#include <iostream>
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
    double kurimas = -1;  // -1: failas nebuvo kuriamas
    double skaitymas = 0;
    double skirstymas = 0;
    double isvedimas = 0;
};

void spausdintiRezultatus(const std::vector<Rezultatas>& rez) {
    std::cout << '\n'
              << std::left << std::setw(12) << "Irasu" << std::right << std::setw(12)
              << "Kurimas" << std::setw(14) << "Nuskaitymas" << std::setw(13) << "Skirstymas"
              << std::setw(12) << "Isvedimas" << std::setw(16) << "Viso (be kur.)" << '\n'
              << std::string(79, '-') << '\n'
              << std::fixed << std::setprecision(4);
    for (const auto& r : rez) {
        std::cout << std::left << std::setw(12) << r.kiekis << std::right << std::setw(12);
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
    bool generuoti = klaustiTaipNe("Generuoti failus is naujo (neegzistuojantys bus sukurti bet kuriuo atveju)?");
    int kartai = ivestiSkaiciu("Kiek kartu kartoti kiekviena testa (rezultatas - vidurkis)? ", 1, 10);

    std::vector<Rezultatas> rezultatai;
    for (int d = 0; d < iki; ++d) {
        Rezultatas r;
        r.kiekis = TESTO_DYDZIAI[d];
        const std::string nr = std::to_string(r.kiekis);
        const std::string failas = "studentai" + nr + ".txt";
        std::cout << "\n--- " << failas << " ---\n";

        if (generuoti || !std::filesystem::exists(failas)) {
            Laikmatis t;
            generuotiFaila(failas, r.kiekis, TESTO_ND_KIEKIS);
            r.kurimas = t.sekundes();
            std::cout << "Failo kurimas:            " << r.kurimas << " s\n";
        }

        for (int k = 0; k < kartai; ++k) {
            Laikmatis t;
            std::vector<Studentas> studentai = skaitytiFaila(failas);
            double skaitymas = t.sekundes();

            t.is_naujo();
            std::vector<Studentas> vargsiukai, kietiakai;
            skirstyti(studentai, vargsiukai, kietiakai);
            double skirstymas = t.sekundes();

            t.is_naujo();
            rasytiFaila("vargsiukai" + nr + ".txt", vargsiukai);
            rasytiFaila("kietiakai" + nr + ".txt", kietiakai);
            double isvedimas = t.sekundes();

            std::cout << "[" << k + 1 << "] nuskaitymas " << skaitymas << " s, skirstymas "
                      << skirstymas << " s, isvedimas " << isvedimas << " s  (vargsiuku: "
                      << vargsiukai.size() << ", kietiaku: " << kietiakai.size() << ")\n";
            r.skaitymas += skaitymas / kartai;
            r.skirstymas += skirstymas / kartai;
            r.isvedimas += isvedimas / kartai;
        }
        rezultatai.push_back(r);
    }
    spausdintiRezultatus(rezultatai);
}
