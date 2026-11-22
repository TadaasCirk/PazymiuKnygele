#include "Failai.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::vector<Studentas> skaitytiFaila(const std::string& failas) {
    std::ifstream in(failas);
    if (!in) throw std::runtime_error("nepavyko atidaryti failo '" + failas + "'");

    std::vector<Studentas> studentai;
    std::string eilute;
    std::getline(in, eilute);  // antraste
    std::size_t nr = 1;

    while (std::getline(in, eilute)) {
        ++nr;
        if (eilute.find_first_not_of(" \t\r") == std::string::npos) continue;  // tuscia eilute
        std::istringstream iss(eilute);
        Studentas s;
        try {
            iss >> s;
            studentai.push_back(s);
        } catch (const std::invalid_argument& e) {
            std::cerr << "Ispejimas: " << failas << ", " << nr << " eilute praleista: "
                      << e.what() << '\n';
        }
    }
    return studentai;
}

void spausdintiLentele(std::ostream& os, const std::vector<Studentas>& studentai) {
    spausdintiAntraste(os);
    for (const auto& s : studentai) os << s << '\n';
}
