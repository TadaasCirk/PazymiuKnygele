#include "Ivestis.h"

#include <iostream>
#include <limits>
#include <stdexcept>

#include "Generatorius.h"

namespace {
void isvalytiIvesti() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void tikrintiEOF() {
    if (std::cin.eof()) throw std::runtime_error("ivestis netiketai baigesi");
}
}  // namespace

int ivestiSkaiciu(const std::string& klausimas, int min, int max) {
    int x;
    while (true) {
        std::cout << klausimas;
        if (std::cin >> x && x >= min && x <= max) return x;
        tikrintiEOF();
        std::cout << "Iveskite skaiciu nuo " << min << " iki " << max << ".\n";
        isvalytiIvesti();
    }
}

bool klaustiTaipNe(const std::string& klausimas) {
    char c;
    std::cout << klausimas << " (t/n): ";
    if (!(std::cin >> c)) return false;
    return c == 't' || c == 'T';
}

std::string ivestiEilute(const std::string& klausimas, const std::string& numatyta) {
    std::cout << klausimas;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string eilute;
    std::getline(std::cin, eilute);
    tikrintiEOF();
    while (!eilute.empty() && (eilute.back() == ' ' || eilute.back() == '\r')) eilute.pop_back();
    return eilute.empty() ? numatyta : eilute;
}

void ivestiRanka(std::vector<Studentas>& studentai) {
    while (true) {
        std::cout << "Iveskite viena eilute: Vardas Pavarde ND1 ND2 ... Egzaminas\n"
                     "(namu darbu galima ivesti kiek norite, paskutinis skaicius - egzaminas;\n"
                     " ivedima baikite paspausdami Enter)\n> ";
        Studentas s;
        try {
            if (!(std::cin >> s)) break;  // ivesties pabaiga
            studentai.push_back(s);
        } catch (const std::invalid_argument& e) {
            std::cout << "Klaida: " << e.what() << ". Bandykite dar karta.\n";
            continue;
        }
        if (!klaustiTaipNe("Ar ivesti dar viena studenta?")) break;
    }
}

void ivestiSuGeneruotaisPazymiais(std::vector<Studentas>& studentai) {
    do {
        std::string vardas, pavarde;
        std::cout << "Iveskite varda ir pavarde: ";
        if (!(std::cin >> vardas >> pavarde)) break;
        int n = ivestiSkaiciu("Kiek namu darbu sugeneruoti? ", 0, 100);
        studentai.emplace_back(vardas, pavarde, atsitiktiniaiPazymiai(n), atsitiktinisPazymys());
    } while (klaustiTaipNe("Ar ivesti dar viena studenta?"));
}

void generuotiStudentus(std::vector<Studentas>& studentai) {
    int kiek = ivestiSkaiciu("Kiek studentu sugeneruoti? ", 1, 1000);
    int n = ivestiSkaiciu("Kiek namu darbu kiekvienam? ", 0, 100);
    studentai.reserve(studentai.size() + kiek);
    for (int i = 0; i < kiek; ++i) studentai.push_back(atsitiktinisStudentas(n));
}
