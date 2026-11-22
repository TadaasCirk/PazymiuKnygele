#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <iosfwd>
#include <string>
#include <string_view>
#include <vector>

// Galutinio balo skaiciavimo budas
enum class Metodas { Vidurkis, Mediana };

// Kurie galutiniai balai rodomi isvedant
enum class Rodymas { Vidurkis, Mediana, Abu };

class Studentas {
private:
    std::string vardas_;
    std::string pavarde_;
    std::vector<int> nd_;   // namu darbu rezultatai (kiekis nezinomas is anksto)
    int egz_;
    double galVid_;         // galutinis pagal vidurki
    double galMed_;         // galutinis pagal mediana

public:
    // Isvedimo nustatymai (bendri visiems studentams)
    static inline Rodymas rodymas = Rodymas::Abu;
    static constexpr int VARDO_PLOTIS = 16;
    static constexpr int BALO_PLOTIS = 18;

    // Konstruktoriai
    Studentas();
    Studentas(std::string vardas, std::string pavarde, std::vector<int> nd, int egz);

    // Triju taisykle
    Studentas(const Studentas& kitas);
    Studentas& operator=(const Studentas& kitas);
    ~Studentas();

    // Getteriai
    const std::string& vardas() const { return vardas_; }
    const std::string& pavarde() const { return pavarde_; }
    const std::vector<int>& nd() const { return nd_; }
    int egzaminas() const { return egz_; }
    double galutinis(Metodas metodas) const;

    // Galutinio balo skaiciavimas (0.4 * vidurkis/mediana + 0.6 * egzaminas)
    double skaiciuotiGalutini(Metodas metodas) const;

    // Ivedimas: viena eilute "Vardas Pavarde ND1 ... NDk Egzaminas".
    // Esant klaidingiems duomenims meta std::invalid_argument.
    friend std::istream& operator>>(std::istream& is, Studentas& s);

    // Isvedimas: Pavarde Vardas Galutinis (Vid.) / (Med.) - pagal Studentas::rodymas
    friend std::ostream& operator<<(std::ostream& os, const Studentas& s);
};

// Isskaido eilute "Vardas Pavarde ND1 ... NDk Egzaminas" i dalis.
// Esant klaidingiems duomenims meta std::invalid_argument.
void skaidytiEilute(std::string_view eilute, std::string& vardas, std::string& pavarde,
                    std::vector<int>& nd, int& egz);

// Pagalbines funkcijos
double vidurkis(const std::vector<int>& v);
double mediana(std::vector<int> v);
void spausdintiAntraste(std::ostream& os);

// Rikiavimo kriterijai
bool pagalPavarde(const Studentas& a, const Studentas& b);
bool pagalVarda(const Studentas& a, const Studentas& b);

#endif
