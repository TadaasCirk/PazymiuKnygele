// Pazymiu knygele - v0.1
// Studentu duomenu ivedimas ir galutinio balo skaiciavimas:
//   galutinis = 0.4 * vidurkis (arba mediana) + 0.6 * egzaminas

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numeric>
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

int main() {
    std::vector<Studentas> studentai;

    char dar = 't';
    while (dar == 't' || dar == 'T') {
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
        std::cout << "Ar ivesti dar viena studenta? (t/n): ";
        std::cin >> dar;
    }

    int pasirinkimas = 0;
    while (pasirinkimas != 1 && pasirinkimas != 2) {
        std::cout << "Galutinis balas pagal: 1 - vidurki, 2 - mediana: ";
        if (!(std::cin >> pasirinkimas)) {
            if (std::cin.eof()) return 1;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    Studentas::rodomas = (pasirinkimas == 1) ? Metodas::Vidurkis : Metodas::Mediana;

    std::cout << '\n' << std::left << std::setw(15) << "Pavarde"
              << std::setw(15) << "Vardas"
              << (pasirinkimas == 1 ? "Galutinis (Vid.)" : "Galutinis (Med.)") << '\n'
              << std::string(50, '-') << '\n';
    for (const auto& s : studentai) std::cout << s << '\n';
    return 0;
}
