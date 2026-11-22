#ifndef IVESTIS_H
#define IVESTIS_H

#include <string>
#include <vector>

#include "Studentas.h"

// Saugus sveikojo skaiciaus ivedimas is std::cin intervale [min; max]
int ivestiSkaiciu(const std::string& klausimas, int min, int max);

// Klausimas, i kuri atsakoma t/n
bool klaustiTaipNe(const std::string& klausimas);

// Eilutes ivedimas (tuscia eilute -> grazinama numatytoji reiksme)
std::string ivestiEilute(const std::string& klausimas, const std::string& numatyta);

// Ivedimo budai
void ivestiRanka(std::vector<Studentas>& studentai);
void ivestiSuGeneruotaisPazymiais(std::vector<Studentas>& studentai);
void generuotiStudentus(std::vector<Studentas>& studentai);

#endif
