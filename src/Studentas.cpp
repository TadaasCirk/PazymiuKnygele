#include "Studentas.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>

// ---------------- Konstruktoriai ir triju taisykle ----------------

Studentas::Studentas() : egz_(0), galVid_(0.0), galMed_(0.0) {}

Studentas::Studentas(const std::string& vardas, const std::string& pavarde,
                     const std::vector<int>& nd, int egz)
    : vardas_(vardas), pavarde_(pavarde), nd_(nd), egz_(egz),
      galVid_(skaiciuotiGalutini(Metodas::Vidurkis)),
      galMed_(skaiciuotiGalutini(Metodas::Mediana)) {}

Studentas::Studentas(const Studentas& kitas)
    : vardas_(kitas.vardas_), pavarde_(kitas.pavarde_), nd_(kitas.nd_),
      egz_(kitas.egz_), galVid_(kitas.galVid_), galMed_(kitas.galMed_) {}

Studentas& Studentas::operator=(const Studentas& kitas) {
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

Studentas::~Studentas() { nd_.clear(); }

// ---------------- Skaiciavimai ----------------

double vidurkis(const std::vector<int>& v) {
    if (v.empty()) return 0.0;
    return std::accumulate(v.begin(), v.end(), 0.0) / v.size();
}

double mediana(std::vector<int> v) {
    if (v.empty()) return 0.0;
    std::sort(v.begin(), v.end());
    std::size_t vid = v.size() / 2;
    return (v.size() % 2 == 0) ? (v.at(vid - 1) + v.at(vid)) / 2.0 : v.at(vid);
}

double Studentas::skaiciuotiGalutini(Metodas metodas) const {
    double nd = (metodas == Metodas::Vidurkis) ? vidurkis(nd_) : mediana(nd_);
    return 0.4 * nd + 0.6 * egz_;
}

double Studentas::galutinis(Metodas metodas) const {
    return metodas == Metodas::Vidurkis ? galVid_ : galMed_;
}

// ---------------- Ivedimas / isvedimas ----------------

namespace {
int nuskaitytiPazymi(const std::string& zodis) {
    std::size_t pab = 0;
    int p = 0;
    try {
        p = std::stoi(zodis, &pab);
    } catch (const std::exception&) {
        throw std::invalid_argument("netinkamas pazymys '" + zodis + "'");
    }
    if (pab != zodis.size())
        throw std::invalid_argument("netinkamas pazymys '" + zodis + "'");
    if (p < 1 || p > 10)
        throw std::invalid_argument("pazymys " + zodis + " nepatenka i intervala 1-10");
    return p;
}
}  // namespace

std::istream& operator>>(std::istream& is, Studentas& s) {
    std::string eilute;
    if (!std::getline(is >> std::ws, eilute)) return is;

    std::istringstream iss(eilute);
    std::string vardas, pavarde, zodis;
    if (!(iss >> vardas >> pavarde))
        throw std::invalid_argument("truksta vardo arba pavardes");

    std::vector<int> pazymiai;
    while (iss >> zodis) pazymiai.push_back(nuskaitytiPazymi(zodis));
    if (pazymiai.empty())
        throw std::invalid_argument("nenurodytas egzamino rezultatas");

    int egz = pazymiai.back();
    pazymiai.pop_back();
    s = Studentas(vardas, pavarde, pazymiai, egz);
    return is;
}

std::ostream& operator<<(std::ostream& os, const Studentas& s) {
    os << std::left << std::setw(Studentas::VARDO_PLOTIS) << s.pavarde_
       << std::setw(Studentas::VARDO_PLOTIS) << s.vardas_
       << std::right << std::fixed << std::setprecision(2);
    if (Studentas::rodymas != Rodymas::Mediana)
        os << std::setw(Studentas::BALO_PLOTIS) << s.galVid_;
    if (Studentas::rodymas != Rodymas::Vidurkis)
        os << std::setw(Studentas::BALO_PLOTIS) << s.galMed_;
    return os;
}

void spausdintiAntraste(std::ostream& os) {
    int plotis = 2 * Studentas::VARDO_PLOTIS;
    os << std::left << std::setw(Studentas::VARDO_PLOTIS) << "Pavarde"
       << std::setw(Studentas::VARDO_PLOTIS) << "Vardas" << std::right;
    if (Studentas::rodymas != Rodymas::Mediana) {
        os << std::setw(Studentas::BALO_PLOTIS) << "Galutinis (Vid.)";
        plotis += Studentas::BALO_PLOTIS;
    }
    if (Studentas::rodymas != Rodymas::Vidurkis) {
        os << std::setw(Studentas::BALO_PLOTIS) << "Galutinis (Med.)";
        plotis += Studentas::BALO_PLOTIS;
    }
    os << '\n' << std::string(plotis, '-') << '\n';
}

// ---------------- Rikiavimas ----------------

bool pagalPavarde(const Studentas& a, const Studentas& b) {
    if (a.pavarde() != b.pavarde()) return a.pavarde() < b.pavarde();
    return a.vardas() < b.vardas();
}

bool pagalVarda(const Studentas& a, const Studentas& b) {
    if (a.vardas() != b.vardas()) return a.vardas() < b.vardas();
    return a.pavarde() < b.pavarde();
}
