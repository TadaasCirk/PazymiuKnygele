#ifndef FAILAI_H
#define FAILAI_H

#include <fstream>
#include <iosfwd>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Studentas.h"

namespace failai_detail {
constexpr std::size_t BUFERIS = 1 << 20;  // 1 MiB

void pridetiAntraste(std::string& buf);
void pridetiStudenta(std::string& buf, const Studentas& s);
void pranestiApieKlaida(const std::string& failas, std::size_t nr, const char* klaida);
}  // namespace failai_detail

// Nuskaito studentus is failo i bet kuri konteineri (vector, list, deque).
// Pirmoji eilute - antraste. Jei failo atidaryti nepavyksta, meta std::runtime_error.
// Klaidingos eilutes praleidziamos, apie jas pranesama std::cerr.
template <class Konteineris>
void skaitytiFaila(const std::string& failas, Konteineris& studentai) {
    std::vector<char> buferis(failai_detail::BUFERIS);
    std::ifstream in;
    in.rdbuf()->pubsetbuf(buferis.data(), static_cast<std::streamsize>(buferis.size()));
    in.open(failas);
    if (!in) throw std::runtime_error("nepavyko atidaryti failo '" + failas + "'");

    std::string eilute, vardas, pavarde;
    std::vector<int> nd;
    int egz = 0;
    std::getline(in, eilute);  // antraste
    std::size_t nr = 1;

    while (std::getline(in, eilute)) {
        ++nr;
        if (eilute.find_first_not_of(" \t\r") == std::string::npos) continue;  // tuscia eilute
        try {
            skaidytiEilute(eilute, vardas, pavarde, nd, egz);
            studentai.emplace_back(vardas, pavarde, nd, egz);
        } catch (const std::invalid_argument& e) {
            failai_detail::pranestiApieKlaida(failas, nr, e.what());
        }
    }
}

inline std::vector<Studentas> skaitytiFaila(const std::string& failas) {
    std::vector<Studentas> studentai;
    skaitytiFaila(failas, studentai);
    return studentai;
}

// Iraso studentus i faila: Vardas Pavarde Galutinis (Vid.) Galutinis (Med.)
// Jei failo sukurti nepavyksta, meta std::runtime_error.
template <class Konteineris>
void rasytiFaila(const std::string& failas, const Konteineris& studentai) {
    std::ofstream out(failas, std::ios::binary);
    if (!out) throw std::runtime_error("nepavyko sukurti failo '" + failas + "'");

    std::string buf;
    buf.reserve(failai_detail::BUFERIS + 256);
    failai_detail::pridetiAntraste(buf);
    for (const auto& s : studentai) {
        failai_detail::pridetiStudenta(buf, s);
        if (buf.size() >= failai_detail::BUFERIS) {
            out.write(buf.data(), static_cast<std::streamsize>(buf.size()));
            buf.clear();
        }
    }
    out.write(buf.data(), static_cast<std::streamsize>(buf.size()));
    if (!out) throw std::runtime_error("klaida rasant i faila '" + failas + "'");
}

// Isveda studentu lentele (antraste + eilutes)
template <class Konteineris>
void spausdintiLentele(std::ostream& os, const Konteineris& studentai) {
    spausdintiAntraste(os);
    for (const auto& s : studentai) os << s << '\n';
}

#endif
