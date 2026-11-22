#include "Generatorius.h"

#include <random>
#include <string>

namespace {
std::mt19937& generatorius() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}
}  // namespace

int atsitiktinisPazymys() {
    static std::uniform_int_distribution<int> dist(1, 10);
    return dist(generatorius());
}

std::vector<int> atsitiktiniaiPazymiai(std::size_t n) {
    std::vector<int> nd(n);
    for (auto& p : nd) p = atsitiktinisPazymys();
    return nd;
}

Studentas atsitiktinisStudentas(std::size_t ndKiekis) {
    static const std::vector<std::string> vardai = {
        "Jonas", "Petras", "Tomas", "Lukas", "Mantas", "Ieva", "Greta", "Ruta", "Egle", "Asta"};
    static const std::vector<std::string> pavardes = {
        "Kazlauskas", "Jankauskas", "Petrauskas", "Stankevicius", "Vasiliauskas",
        "Zukauskas", "Butkus", "Paulauskas", "Urbonas", "Kavaliauskas"};
    std::uniform_int_distribution<std::size_t> v(0, vardai.size() - 1);
    std::uniform_int_distribution<std::size_t> p(0, pavardes.size() - 1);
    return Studentas(vardai[v(generatorius())], pavardes[p(generatorius())],
                     atsitiktiniaiPazymiai(ndKiekis), atsitiktinisPazymys());
}
