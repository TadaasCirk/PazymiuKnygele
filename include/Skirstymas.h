#ifndef SKIRSTYMAS_H
#define SKIRSTYMAS_H

#include "Studentas.h"

// Riba, nuo kurios studentas laikomas "kietiaku"
constexpr double SKIRSTYMO_RIBA = 5.0;

// Suskirsto studentus i dvi grupes pagal galutini bala:
//   < 5.0  -> vargsiukai,  >= 5.0 -> kietiakai.
// Bendras konteineris nekeiciamas (studentai nukopijuojami).
// Veikia su std::vector, std::list ir std::deque.
template <class Konteineris>
void skirstyti(const Konteineris& studentai, Konteineris& vargsiukai, Konteineris& kietiakai,
               Metodas metodas = Metodas::Vidurkis) {
    for (const auto& s : studentai) {
        if (s.galutinis(metodas) < SKIRSTYMO_RIBA)
            vargsiukai.push_back(s);
        else
            kietiakai.push_back(s);
    }
}

#endif
