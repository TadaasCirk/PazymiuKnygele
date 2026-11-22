#ifndef FAILAI_H
#define FAILAI_H

#include <iosfwd>
#include <string>
#include <vector>

#include "Studentas.h"

// Nuskaito studentus is failo (pirmoji eilute - antraste).
// Jei failo atidaryti nepavyksta, meta std::runtime_error.
// Klaidingos eilutes praleidziamos, apie jas pranesama std::cerr.
std::vector<Studentas> skaitytiFaila(const std::string& failas);

// Iraso studentus i faila: Vardas Pavarde Galutinis (Vid.) Galutinis (Med.)
// Jei failo sukurti nepavyksta, meta std::runtime_error.
void rasytiFaila(const std::string& failas, const std::vector<Studentas>& studentai);

// Isveda studentu lentele (antraste + eilutes)
void spausdintiLentele(std::ostream& os, const std::vector<Studentas>& studentai);

#endif
