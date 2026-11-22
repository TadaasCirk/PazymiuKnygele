#ifndef GENERATORIUS_H
#define GENERATORIUS_H

#include <cstddef>
#include <vector>

#include "Studentas.h"

// Atsitiktinis pazymys intervale [1; 10]
int atsitiktinisPazymys();

// n atsitiktiniu pazymiu
std::vector<int> atsitiktiniaiPazymiai(std::size_t n);

// Studentas su atsitiktiniu vardu, pavarde ir pazymiais
Studentas atsitiktinisStudentas(std::size_t ndKiekis);

#endif
