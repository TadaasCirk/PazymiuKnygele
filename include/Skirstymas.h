#ifndef SKIRSTYMAS_H
#define SKIRSTYMAS_H

#include "Studentas.h"

// Riba, nuo kurios studentas laikomas "kietiaku"
constexpr double SKIRSTYMO_RIBA = 5.0;

inline bool yraVargsiukas(const Studentas& s, Metodas metodas = Metodas::Vidurkis) {
    return s.galutinis(metodas) < SKIRSTYMO_RIBA;
}

// 1 strategija: bendras konteineris skaidomas i du naujus to paties tipo konteinerius.
//   < 5.0 -> vargsiukai, >= 5.0 -> kietiakai. Bendras konteineris nekeiciamas, t.y.
//   kiekvienas studentas atmintyje laikomas du kartus.
// Veikia su std::vector, std::list ir std::deque.
template <class Konteineris>
void skirstytiKopijuojant(const Konteineris& studentai, Konteineris& vargsiukai,
                          Konteineris& kietiakai, Metodas metodas = Metodas::Vidurkis) {
    for (const auto& s : studentai) {
        if (yraVargsiukas(s, metodas))
            vargsiukai.push_back(s);
        else
            kietiakai.push_back(s);
    }
}

#endif
