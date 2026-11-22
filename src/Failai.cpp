#include "Failai.h"

#include <charconv>

namespace {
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

namespace failai_detail {
void pridetiAntraste(std::string& buf) {
    pridetiLauka(buf, "Vardas", 16);
    pridetiLauka(buf, "Pavarde", 16);
    buf += "Galutinis (Vid.)  Galutinis (Med.)\n";
}

void pridetiStudenta(std::string& buf, const Studentas& s) {
    pridetiLauka(buf, s.vardas(), 16);
    pridetiLauka(buf, s.pavarde(), 16);
    pridetiBala(buf, s.galutinis(Metodas::Vidurkis), 16);
    pridetiBala(buf, s.galutinis(Metodas::Mediana), 18);
    buf.push_back('\n');
}

void pranestiApieKlaida(const std::string& failas, std::size_t nr, const char* klaida) {
    std::cerr << "Ispejimas: " << failas << ", " << nr << " eilute praleista: " << klaida
              << '\n';
}
}  // namespace failai_detail
