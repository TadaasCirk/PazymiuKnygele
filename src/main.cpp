// Pazymiu knygele - v0.1
// Studentu duomenu ivedimas ir galutinio balo skaiciavimas:
//   galutinis = 0.4 * vidurkis (arba mediana) + 0.6 * egzaminas

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

enum class Metodas { Vidurkis, Mediana };

class Studentas {
private:
    std::string vardas_;
    std::string pavarde_;
    int* nd_;            // namu darbu rezultatai (dinaminis masyvas)
    std::size_t n_;      // namu darbu skaicius
    int egz_;
    double galVid_;      // galutinis pagal vidurki
    double galMed_;      // galutinis pagal mediana

public:
    // Kuris galutinis balas rodomas isvedant (pasirenka vartotojas)
    static inline Metodas rodomas = Metodas::Vidurkis;

    // Konstruktoriai
    Studentas() : nd_(nullptr), n_(0), egz_(0), galVid_(0.0), galMed_(0.0) {}

    Studentas(const std::string& vardas, const std::string& pavarde,
              const int* nd, std::size_t n, int egz)
        : vardas_(vardas), pavarde_(pavarde),
          nd_(n ? new int[n] : nullptr), n_(n), egz_(egz),
          galVid_(0.0), galMed_(0.0) {
        std::copy(nd, nd + n, nd_);
        galVid_ = skaiciuotiGalutini(Metodas::Vidurkis);
        galMed_ = skaiciuotiGalutini(Metodas::Mediana);
    }

    // Triju taisykle: kopijavimo konstruktorius
    Studentas(const Studentas& kitas)
        : vardas_(kitas.vardas_), pavarde_(kitas.pavarde_),
          nd_(kitas.n_ ? new int[kitas.n_] : nullptr), n_(kitas.n_),
          egz_(kitas.egz_), galVid_(kitas.galVid_), galMed_(kitas.galMed_) {
        std::copy(kitas.nd_, kitas.nd_ + kitas.n_, nd_);
    }

    // Triju taisykle: priskyrimo-kopijavimo operatorius
    Studentas& operator=(const Studentas& kitas) {
        if (this != &kitas) {
            int* naujas = kitas.n_ ? new int[kitas.n_] : nullptr;
            std::copy(kitas.nd_, kitas.nd_ + kitas.n_, naujas);
            delete[] nd_;
            nd_ = naujas;
            n_ = kitas.n_;
            vardas_ = kitas.vardas_;
            pavarde_ = kitas.pavarde_;
            egz_ = kitas.egz_;
            galVid_ = kitas.galVid_;
            galMed_ = kitas.galMed_;
        }
        return *this;
    }

    // Triju taisykle: destruktorius
    ~Studentas() { delete[] nd_; }

    // Galutinio balo skaiciavimas pagal vidurki arba mediana
    double skaiciuotiGalutini(Metodas metodas) const {
        double nd = 0.0;
        if (n_ > 0) {
            if (metodas == Metodas::Vidurkis) {
                double suma = 0.0;
                for (std::size_t i = 0; i < n_; ++i) suma += nd_[i];
                nd = suma / n_;
            } else {
                std::vector<int> kopija(nd_, nd_ + n_);
                std::sort(kopija.begin(), kopija.end());
                std::size_t vid = n_ / 2;
                nd = (n_ % 2 == 0) ? (kopija[vid - 1] + kopija[vid]) / 2.0
                                   : kopija[vid];
            }
        }
        return 0.4 * nd + 0.6 * egz_;
    }

    double galutinis(Metodas metodas) const {
        return metodas == Metodas::Vidurkis ? galVid_ : galMed_;
    }

    // Ivedimas formatu: Vardas Pavarde n ND1 ... NDn Egzaminas
    friend std::istream& operator>>(std::istream& is, Studentas& s) {
        std::string vardas, pavarde;
        std::size_t n = 0;
        if (!(is >> vardas >> pavarde >> n)) return is;

        int* nd = n ? new int[n] : nullptr;
        for (std::size_t i = 0; i < n; ++i) {
            if (!(is >> nd[i]) || nd[i] < 1 || nd[i] > 10) {
                delete[] nd;
                is.setstate(std::ios::failbit);
                return is;
            }
        }
        int egz = 0;
        if (!(is >> egz) || egz < 1 || egz > 10) {
            delete[] nd;
            is.setstate(std::ios::failbit);
            return is;
        }
        s = Studentas(vardas, pavarde, nd, n, egz);
        delete[] nd;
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
        std::cout << "Iveskite: Vardas Pavarde n ND1 ... NDn Egzaminas\n> ";
        Studentas s;
        if (std::cin >> s) {
            studentai.push_back(s);
        } else {
            std::cout << "Klaidingi duomenys (pazymiai turi buti 1-10), bandykite dar karta.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cout << "Ar ivesti dar viena studenta? (t/n): ";
        std::cin >> dar;
    }

    int pasirinkimas = 0;
    while (pasirinkimas != 1 && pasirinkimas != 2) {
        std::cout << "Galutinis balas pagal: 1 - vidurki, 2 - mediana: ";
        if (!(std::cin >> pasirinkimas)) {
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
