// Pazymiu knygele - v0.1
// Studentu duomenu ivedimas ir galutinio balo skaiciavimas:
//   galutinis = 0.4 * vidurkis + 0.6 * egzaminas

#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

class Studentas {
private:
    std::string vardas_;
    std::string pavarde_;
    int* nd_;            // namu darbu rezultatai (dinaminis masyvas)
    std::size_t n_;      // namu darbu skaicius
    int egz_;
    double galutinis_;

public:
    // Konstruktoriai
    Studentas() : nd_(nullptr), n_(0), egz_(0), galutinis_(0.0) {}

    Studentas(const std::string& vardas, const std::string& pavarde,
              const int* nd, std::size_t n, int egz)
        : vardas_(vardas), pavarde_(pavarde),
          nd_(n ? new int[n] : nullptr), n_(n), egz_(egz), galutinis_(0.0) {
        std::copy(nd, nd + n, nd_);
        skaiciuotiGalutini();
    }

    // Triju taisykle: kopijavimo konstruktorius
    Studentas(const Studentas& kitas)
        : vardas_(kitas.vardas_), pavarde_(kitas.pavarde_),
          nd_(kitas.n_ ? new int[kitas.n_] : nullptr), n_(kitas.n_),
          egz_(kitas.egz_), galutinis_(kitas.galutinis_) {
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
            galutinis_ = kitas.galutinis_;
        }
        return *this;
    }

    // Triju taisykle: destruktorius
    ~Studentas() { delete[] nd_; }

    // Galutinio balo skaiciavimas pagal vidurki
    void skaiciuotiGalutini() {
        double vidurkis = 0.0;
        if (n_ > 0) {
            double suma = 0.0;
            for (std::size_t i = 0; i < n_; ++i) suma += nd_[i];
            vidurkis = suma / n_;
        }
        galutinis_ = 0.4 * vidurkis + 0.6 * egz_;
    }

    double galutinis() const { return galutinis_; }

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

    // Isvedimas: Pavarde Vardas Galutinis
    friend std::ostream& operator<<(std::ostream& os, const Studentas& s) {
        os << std::left << std::setw(15) << s.pavarde_
           << std::setw(15) << s.vardas_
           << std::fixed << std::setprecision(2) << s.galutinis_;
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

    std::cout << '\n' << std::left << std::setw(15) << "Pavarde"
              << std::setw(15) << "Vardas" << "Galutinis (Vid.)\n"
              << std::string(50, '-') << '\n';
    for (const auto& s : studentai) std::cout << s << '\n';
    return 0;
}
