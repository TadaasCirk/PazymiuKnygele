#ifndef SKIRSTYMAS_H
#define SKIRSTYMAS_H

#include <algorithm>
#include <iterator>
#include <vector>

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

// 2 strategija: naudojamas tik vienas naujas konteineris "vargsiukai".
//   Vargsiukas nukopijuojamas i "vargsiukai" ir istrinamas is bendro konteinerio, todel
//   bendrame konteineryje lieka tik kietiakai. std::vector ir std::deque atveju kiekvienas
//   trynimas is vidurio perstumia likusius elementus - O(n^2) sudetingumas.
template <class Konteineris>
void skirstytiTrinant(Konteineris& studentai, Konteineris& vargsiukai,
                      Metodas metodas = Metodas::Vidurkis) {
    for (auto it = studentai.begin(); it != studentai.end();) {
        if (yraVargsiukas(*it, metodas)) {
            vargsiukai.push_back(*it);
            it = studentai.erase(it);
        } else {
            ++it;
        }
    }
}

// 3 strategija (tik std::vector): 2 strategijos rezultatas pasiekiamas standartiniais
// algoritmais, kurie studentus perstumia vienu perejimu - O(n) vietoj O(n^2).

// 3a: std::partition - kietiakai perkeliami i pradzia, vargsiukai i gala; galas
//     nukopijuojamas i "vargsiukai" ir vienu erase() pasalinamas. Tvarka nesaugoma.
inline void skirstytiPartition(std::vector<Studentas>& studentai,
                               std::vector<Studentas>& vargsiukai,
                               Metodas metodas = Metodas::Vidurkis) {
    auto riba = std::partition(studentai.begin(), studentai.end(),
                               [metodas](const Studentas& s) { return !yraVargsiukas(s, metodas); });
    vargsiukai.assign(riba, studentai.end());
    studentai.erase(riba, studentai.end());
}

// 3b: std::stable_partition - kaip 3a, bet islaikoma pradine studentu tvarka.
inline void skirstytiStablePartition(std::vector<Studentas>& studentai,
                                     std::vector<Studentas>& vargsiukai,
                                     Metodas metodas = Metodas::Vidurkis) {
    auto riba = std::stable_partition(
        studentai.begin(), studentai.end(),
        [metodas](const Studentas& s) { return !yraVargsiukas(s, metodas); });
    vargsiukai.assign(riba, studentai.end());
    studentai.erase(riba, studentai.end());
}

// 3c: std::remove_copy_if + std::remove_if - vargsiukai nukopijuojami i nauja
//     konteineri, tada pasalinami is bendro ("erase-remove" idioma). Tvarka islaikoma.
inline void skirstytiRemoveIf(std::vector<Studentas>& studentai,
                              std::vector<Studentas>& vargsiukai,
                              Metodas metodas = Metodas::Vidurkis) {
    std::remove_copy_if(studentai.begin(), studentai.end(), std::back_inserter(vargsiukai),
                        [metodas](const Studentas& s) { return !yraVargsiukas(s, metodas); });
    studentai.erase(std::remove_if(studentai.begin(), studentai.end(),
                                   [metodas](const Studentas& s) { return yraVargsiukas(s, metodas); }),
                    studentai.end());
}

#endif
