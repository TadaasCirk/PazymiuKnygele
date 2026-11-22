// Pazymiu knygele - v0.2
// Studentu duomenu ivedimas / generavimas / nuskaitymas is failo ir galutinio balo
// skaiciavimas:  galutinis = 0.4 * vidurkis (arba mediana) + 0.6 * egzaminas

#include <algorithm>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <vector>

#include "Analize.h"
#include "Failai.h"
#include "Ivestis.h"
#include "Studentas.h"

int main() {
    try {
        std::vector<Studentas> studentai;

        std::cout << "Duomenu ivedimo budas:\n"
                     "  1 - viskas ivedama ranka\n"
                     "  2 - ivedamas vardas ir pavarde, pazymiai generuojami atsitiktinai\n"
                     "  3 - generuojama viskas (vardai, pavardes ir pazymiai)\n"
                     "  4 - duomenys nuskaitomi is failo\n"
                     "  5 - failu generavimas ir spartos analize\n";
        int budas = ivestiSkaiciu("Pasirinkimas: ", 1, 5);

        if (budas == 5) {
            spartosAnalize();
            return 0;
        }

        switch (budas) {
            case 1: ivestiRanka(studentai); break;
            case 2: ivestiSuGeneruotaisPazymiais(studentai); break;
            case 3: generuotiStudentus(studentai); break;
            case 4:
                while (true) {
                    std::string failas =
                        ivestiEilute("Failo pavadinimas (Enter - kursiokai.txt): ", "kursiokai.txt");
                    try {
                        studentai = skaitytiFaila(failas);
                        break;
                    } catch (const std::runtime_error& e) {
                        std::cout << "Klaida: " << e.what() << '\n';
                        if (!klaustiTaipNe("Bandyti kita faila?")) return 1;
                    }
                }
                break;
        }

        if (studentai.empty()) {
            std::cout << "Studentu sarasas tuscias.\n";
            return 0;
        }

        int rodymas = ivestiSkaiciu(
            "Galutinis balas pagal: 1 - vidurki, 2 - mediana, 3 - abu: ", 1, 3);
        Studentas::rodymas = rodymas == 1   ? Rodymas::Vidurkis
                             : rodymas == 2 ? Rodymas::Mediana
                                            : Rodymas::Abu;

        int rikiavimas = ivestiSkaiciu("Rikiuoti pagal: 1 - pavarde, 2 - varda: ", 1, 2);
        std::sort(studentai.begin(), studentai.end(),
                  rikiavimas == 1 ? pagalPavarde : pagalVarda);

        std::cout << '\n';
        spausdintiLentele(std::cout, studentai);
    } catch (const std::exception& e) {
        std::cerr << "Klaida: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
