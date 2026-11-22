#ifndef ANALIZE_H
#define ANALIZE_H

#include <cstddef>

// Testiniu failu dydziai (irasu skaicius)
constexpr std::size_t TESTO_DYDZIAI[] = {1'000, 10'000, 100'000, 1'000'000, 10'000'000};

// Namu darbu skaicius generuojamuose failuose
constexpr std::size_t TESTO_ND_KIEKIS = 10;

// Interaktyvi spartos analize: failu kurimas, nuskaitymas, skirstymas i dvi grupes
// ir isvedimas i du naujus failus. Kiekvieno zingsnio trukme matuojama atskirai.
void spartosAnalize();

#endif
