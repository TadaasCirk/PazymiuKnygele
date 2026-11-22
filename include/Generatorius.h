#ifndef GENERATORIUS_H
#define GENERATORIUS_H

#include <cstddef>
#include <string>
#include <vector>

#include "Studentas.h"

// Atsitiktinis pazymys intervale [1; 10]
int atsitiktinisPazymys();

// n atsitiktiniu pazymiu
std::vector<int> atsitiktiniaiPazymiai(std::size_t n);

// Studentas su atsitiktiniu vardu, pavarde ir pazymiais
Studentas atsitiktinisStudentas(std::size_t ndKiekis);

// Sukuria studentu faila: "VardasN PavardeN ND1 ... NDk Egz." (N = 1..kiek).
// Jei failo sukurti nepavyksta, meta std::runtime_error.
void generuotiFaila(const std::string& failas, std::size_t kiek, std::size_t ndKiekis);

#endif
