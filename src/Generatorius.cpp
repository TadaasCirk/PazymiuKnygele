#include "Generatorius.h"

#include <charconv>
#include <fstream>
#include <random>
#include <stdexcept>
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

namespace {
void pridetiLauka(std::string& buf, std::string_view tekstas, std::size_t plotis) {
    buf.append(tekstas);
    if (tekstas.size() < plotis) buf.append(plotis - tekstas.size(), ' ');
    else buf.push_back(' ');
}
}  // namespace

void generuotiFaila(const std::string& failas, std::size_t kiek, std::size_t ndKiekis) {
    std::ofstream out(failas, std::ios::binary);
    if (!out) throw std::runtime_error("nepavyko sukurti failo '" + failas + "'");

    constexpr std::size_t BUFERIS = 1 << 20;
    std::string buf;
    buf.reserve(BUFERIS + 256);

    pridetiLauka(buf, "Vardas", 16);
    pridetiLauka(buf, "Pavarde", 16);
    for (std::size_t j = 1; j <= ndKiekis; ++j) pridetiLauka(buf, "ND" + std::to_string(j), 5);
    buf += "Egz.\n";

    char sk[32];
    for (std::size_t i = 1; i <= kiek; ++i) {
        std::string nr = std::to_string(i);
        pridetiLauka(buf, "Vardas" + nr, 16);
        pridetiLauka(buf, "Pavarde" + nr, 16);
        for (std::size_t j = 0; j <= ndKiekis; ++j) {  // ndKiekis ND + egzaminas
            auto [ptr, ec] = std::to_chars(sk, sk + sizeof sk, atsitiktinisPazymys());
            (void)ec;
            if (j < ndKiekis) pridetiLauka(buf, std::string_view(sk, ptr - sk), 5);
            else buf.append(sk, ptr);
        }
        buf.push_back('\n');
        if (buf.size() >= BUFERIS) {
            out.write(buf.data(), static_cast<std::streamsize>(buf.size()));
            buf.clear();
        }
    }
    out.write(buf.data(), static_cast<std::streamsize>(buf.size()));
    if (!out) throw std::runtime_error("klaida rasant i faila '" + failas + "'");
}
