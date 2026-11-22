#include "Failai.h"

#include <charconv>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
constexpr std::size_t BUFERIS = 1 << 20;  // 1 MiB

void pridetiLauka(std::string& buf, const std::string& tekstas, std::size_t plotis) {
    buf.append(tekstas);
    if (tekstas.size() < plotis) buf.append(plotis - tekstas.size(), ' ');
    else buf.push_back(' ');
}

void pridetiBala(std::string& buf, double balas, std::size_t plotis) {
    char sk[32];
    auto [ptr, ec] = std::to_chars(sk, sk + sizeof sk, balas, std::chars_format::fixed, 2);
    (void)ec;
    std::size_t ilgis = static_cast<std::size_t>(ptr - sk);
    if (ilgis < plotis) buf.append(plotis - ilgis, ' ');
    buf.append(sk, ilgis);
}
}  // namespace

std::vector<Studentas> skaitytiFaila(const std::string& failas) {
    std::vector<char> buferis(BUFERIS);
    std::ifstream in;
    in.rdbuf()->pubsetbuf(buferis.data(), static_cast<std::streamsize>(buferis.size()));
    in.open(failas);
    if (!in) throw std::runtime_error("nepavyko atidaryti failo '" + failas + "'");

    std::vector<Studentas> studentai;
    std::string eilute, vardas, pavarde;
    std::vector<int> nd;
    int egz = 0;
    std::getline(in, eilute);  // antraste
    std::size_t nr = 1;

    while (std::getline(in, eilute)) {
        ++nr;
        if (eilute.find_first_not_of(" \t\r") == std::string::npos) continue;  // tuscia eilute
        try {
            skaidytiEilute(eilute, vardas, pavarde, nd, egz);
            studentai.emplace_back(vardas, pavarde, nd, egz);
        } catch (const std::invalid_argument& e) {
            std::cerr << "Ispejimas: " << failas << ", " << nr << " eilute praleista: "
                      << e.what() << '\n';
        }
    }
    return studentai;
}

void rasytiFaila(const std::string& failas, const std::vector<Studentas>& studentai) {
    std::ofstream out(failas, std::ios::binary);
    if (!out) throw std::runtime_error("nepavyko sukurti failo '" + failas + "'");

    std::string buf;
    buf.reserve(BUFERIS + 256);
    pridetiLauka(buf, "Vardas", 16);
    pridetiLauka(buf, "Pavarde", 16);
    buf += "Galutinis (Vid.)  Galutinis (Med.)\n";

    for (const auto& s : studentai) {
        pridetiLauka(buf, s.vardas(), 16);
        pridetiLauka(buf, s.pavarde(), 16);
        pridetiBala(buf, s.galutinis(Metodas::Vidurkis), 16);
        pridetiBala(buf, s.galutinis(Metodas::Mediana), 18);
        buf.push_back('\n');
        if (buf.size() >= BUFERIS) {
            out.write(buf.data(), static_cast<std::streamsize>(buf.size()));
            buf.clear();
        }
    }
    out.write(buf.data(), static_cast<std::streamsize>(buf.size()));
    if (!out) throw std::runtime_error("klaida rasant i faila '" + failas + "'");
}

void spausdintiLentele(std::ostream& os, const std::vector<Studentas>& studentai) {
    spausdintiAntraste(os);
    for (const auto& s : studentai) os << s << '\n';
}
