#ifndef SKIRSTYMAS_H
#define SKIRSTYMAS_H

#include <vector>

#include "Studentas.h"

// Riba, nuo kurios studentas laikomas "kietiaku"
constexpr double SKIRSTYMO_RIBA = 5.0;

// Suskirsto studentus i dvi grupes pagal galutini bala:
//   < 5.0  -> vargsiukai,  >= 5.0 -> kietiakai.
// Bendras konteineris nekeiciamas (studentai nukopijuojami).
void skirstyti(const std::vector<Studentas>& studentai, std::vector<Studentas>& vargsiukai,
               std::vector<Studentas>& kietiakai, Metodas metodas = Metodas::Vidurkis);

#endif
