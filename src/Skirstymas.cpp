#include "Skirstymas.h"

void skirstyti(const std::vector<Studentas>& studentai, std::vector<Studentas>& vargsiukai,
               std::vector<Studentas>& kietiakai, Metodas metodas) {
    for (const auto& s : studentai) {
        if (s.galutinis(metodas) < SKIRSTYMO_RIBA)
            vargsiukai.push_back(s);
        else
            kietiakai.push_back(s);
    }
}
