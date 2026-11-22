// Pazymiu knygele - v0.1
// Studentu duomenu ivedimas ir galutinio balo skaiciavimas:
//   galutinis = 0.4 * vidurkis (arba mediana) + 0.6 * egzaminas

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <vector>

enum class Metodas { Vidurkis, Mediana };

class Studentas {
private:
    std::string vardas_;
    std::string pavarde_;
    std::vector<int> nd_;   // namu darbu rezultatai (kiekis nezinomas is anksto)
    int egz_;
    double galVid_;         // galutinis pagal vidurki
    double galMed_;         // galutinis pagal mediana

public:
    // Kuris galutinis balas rodomas isvedant (pasirenka vartotojas)
    static inline Metodas rodomas = Metodas::Vidurkis;

    // Konstruktoriai
    Studentas() : egz_(0), galVid_(0.0), galMed_(0.0) {}

    Studentas(const std::string& vardas, const std::string& pavarde,
              const std::vector<int>& nd, int egz)
        : vardas_(vardas), pavarde_(pavarde), nd_(nd), egz_(egz),
          galVid_(skaiciuotiGalutini(Metodas::Vidurkis)),
          galMed_(skaiciuotiGalutini(Metodas::Mediana)) {}

    // Triju taisykle: kopijavimo konstruktorius
    Studentas(const Studentas& kitas)
        : vardas_(kitas.vardas_), pavarde_(kitas.pavarde_), nd_(kitas.nd_),
          egz_(kitas.egz_), galVid_(kitas.galVid_), galMed_(kitas.galMed_) {}

    // Triju taisykle: priskyrimo-kopijavimo operatorius
    Studentas& operator=(const Studentas& kitas) {
        if (this != &kitas) {
            vardas_ = kitas.vardas_;
            pavarde_ = kitas.pavarde_;
            nd_ = kitas.nd_;
            egz_ = kitas.egz_;
            galVid_ = kitas.galVid_;
            galMed_ = kitas.galMed_;
        }
        return *this;
    }

    // Triju taisykle: destruktorius
    ~Studentas() { nd_.clear(); }

    // Galutinio balo skaiciavimas pagal vidurki arba mediana
    double skaiciuotiGalutini(Metodas metodas) const {
        double nd = 0.0;
        if (!nd_.empty()) {
            if (metodas == Metodas::Vidurkis) {
                nd = std::accumulate(nd_.begin(), nd_.end(), 0.0) / nd_.size();
            } else {
                std::vector<int> kopija = nd_;
                std::sort(kopija.begin(), kopija.end());
                std::size_t vid = kopija.size() / 2;
                nd = (kopija.size() % 2 == 0) ? (kopija[vid - 1] + kopija[vid]) / 2.0
                                              : kopija[vid];
            }
        }
        return 0.4 * nd + 0.6 * egz_;
    }

    double galutinis(Metodas metodas) const {
        return metodas == Metodas::Vidurkis ? galVid_ : galMed_;
    }

    // Ivedimas: viena eilute "Vardas Pavarde ND1 ND2 ... NDk Egzaminas".
    // Namu darbu skaicius nezinomas - paskutinis eilutes skaicius yra egzaminas.
    friend std::istream& operator>>(std::istream& is, Studentas& s) {
        std::string eilute;
        if (!std::getline(is >> std::ws, eilute)) return is;

        std::istringstream iss(eilute);
        std::string vardas, pavarde;
        std::vector<int> pazymiai;
        int p;
        if (!(iss >> vardas >> pavarde)) { is.setstate(std::ios::failbit); return is; }
        while (iss >> p) {
            if (p < 1 || p > 10) { is.setstate(std::ios::failbit); return is; }
            pazymiai.push_back(p);
        }
        if (!iss.eof() || pazymiai.empty()) { is.setstate(std::ios::failbit); return is; }

        int egz = pazymiai.back();
        pazymiai.pop_back();
        s = Studentas(vardas, pavarde, pazymiai, egz);
        return is;
    }

    // Isvedimas: Pavarde Vardas Galutinis (pasirinktas)
    friend std::ostream& operator<<(std::ostream& os, const Studentas& s) {
        os << std::left << std::setw(15) << s.pavarde_
           << std::setw(15) << s.vardas_
           << std::fixed << std::setprecision(2) << s.galutinis(rodomas);
        return os;
    }
};

// ---------------- Atsitiktinis generavimas ----------------

std::mt19937& generatorius() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}

int atsitiktinisPazymys() {
    static std::uniform_int_distribution<int> dist(1, 10);
    return dist(generatorius());
}

std::vector<int> atsitiktiniaiPazymiai(std::size_t n) {
    std::vector<int> nd(n);
    for (auto& p : nd) p = atsitiktinisPazymys();
    return nd;
}

Studentas atsitiktinisStudentas(std::size_t ndKiekis) {
    static const std::vector<std::string> vardai = {
        "Jonas", "Petras", "Tomas", "Lukas", "Mantas", "Ieva", "Greta", "Ruta", "Egle", "Asta"};
    static const std::vector<std::string> pavardes = {
        "Kazlauskas", "Jankauskas", "Petrauskas", "Stankevicius", "Vasiliauskas",
        "Zukauskas", "Butkus", "Paulauskas", "Urbonas", "Kavaliauskas"};
    std::uniform_int_distribution<std::size_t> v(0, vardai.size() - 1), p(0, pavardes.size() - 1);
    return Studentas(vardai[v(generatorius())], pavardes[p(generatorius())],
                     atsitiktiniaiPazymiai(ndKiekis), atsitiktinisPazymys());
}

// ---------------- Pagalbines ivedimo funkcijos ----------------

int ivestiSkaiciu(const std::string& klausimas, int min, int max) {
    int x;
    while (true) {
        std::cout << klausimas;
        if (std::cin >> x && x >= min && x <= max) return x;
        if (std::cin.eof()) std::exit(1);
        std::cout << "Iveskite skaiciu nuo " << min << " iki " << max << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool klaustiTaipNe(const std::string& klausimas) {
    char c;
    std::cout << klausimas << " (t/n): ";
    if (!(std::cin >> c)) return false;
    return c == 't' || c == 'T';
}

int main() {
    std::vector<Studentas> studentai;

    std::cout << "Duomenu ivedimo budas:\n"
                 "  1 - viskas ivedama ranka\n"
                 "  2 - ivedamas vardas ir pavarde, pazymiai generuojami atsitiktinai\n"
                 "  3 - generuojama viskas (vardai, pavardes ir pazymiai)\n";
    int budas = ivestiSkaiciu("Pasirinkimas: ", 1, 3);

    if (budas == 1) {
        do {
            std::cout << "Iveskite viena eilute: Vardas Pavarde ND1 ND2 ... Egzaminas\n"
                         "(namu darbu galima ivesti kiek norite, paskutinis skaicius - egzaminas;\n"
                         " ivedima baikite paspausdami Enter)\n> ";
            Studentas s;
            if (std::cin >> s) {
                studentai.push_back(s);
            } else if (std::cin.eof()) {
                break;
            } else {
                std::cout << "Klaidingi duomenys (pazymiai turi buti 1-10), bandykite dar karta.\n";
                std::cin.clear();
                continue;
            }
        } while (klaustiTaipNe("Ar ivesti dar viena studenta?"));
    } else if (budas == 2) {
        do {
            std::string vardas, pavarde;
            std::cout << "Iveskite varda ir pavarde: ";
            if (!(std::cin >> vardas >> pavarde)) break;
            int n = ivestiSkaiciu("Kiek namu darbu sugeneruoti? ", 0, 100);
            studentai.emplace_back(vardas, pavarde, atsitiktiniaiPazymiai(n), atsitiktinisPazymys());
        } while (klaustiTaipNe("Ar ivesti dar viena studenta?"));
    } else {
        int kiek = ivestiSkaiciu("Kiek studentu sugeneruoti? ", 1, 1000);
        int n = ivestiSkaiciu("Kiek namu darbu kiekvienam? ", 0, 100);
        for (int i = 0; i < kiek; ++i) studentai.push_back(atsitiktinisStudentas(n));
    }

    int pasirinkimas = ivestiSkaiciu("Galutinis balas pagal: 1 - vidurki, 2 - mediana: ", 1, 2);
    Studentas::rodomas = (pasirinkimas == 1) ? Metodas::Vidurkis : Metodas::Mediana;

    std::cout << '\n' << std::left << std::setw(15) << "Pavarde"
              << std::setw(15) << "Vardas"
              << (pasirinkimas == 1 ? "Galutinis (Vid.)" : "Galutinis (Med.)") << '\n'
              << std::string(50, '-') << '\n';
    for (const auto& s : studentai) std::cout << s << '\n';
    return 0;
}
