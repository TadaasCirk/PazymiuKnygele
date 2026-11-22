#ifndef ATMINTIS_H
#define ATMINTIS_H

#include <cstddef>
#include <list>
#include <string>
#include <type_traits>
#include <vector>

#include "Studentas.h"

// Proceso privati (committed) atmintis baitais; 0, jei nepavyko nustatyti.
// Windows: PROCESS_MEMORY_COUNTERS_EX::PrivateUsage, Linux: VmRSS is /proc/self/status.
std::size_t procesoAtmintis();

namespace atmintis_detail {
inline std::size_t eilutesAtmintis(const std::string& s) {
    // Trumpos eilutes saugomos paciame objekte (SSO); ilgesnems skiriama atmintis heap'e
    std::string tuscia;
    return s.capacity() > tuscia.capacity() ? s.capacity() + 1 : 0;
}

inline std::size_t studentoAtmintis(const Studentas& s) {
    return sizeof(Studentas) + s.nd().capacity() * sizeof(int) +
           eilutesAtmintis(s.vardas()) + eilutesAtmintis(s.pavarde());
}
}  // namespace atmintis_detail

// Ivertina, kiek atminties uzima konteineris kartu su jame esanciais studentais (baitais).
// Ivertinimas nevertina atminties skirstytuvo (allocator) papildomu sanaudu.
template <class Konteineris>
std::size_t konteinerioAtmintis(const Konteineris& c) {
    std::size_t baitai = 0;
    for (const auto& s : c) baitai += atmintis_detail::studentoAtmintis(s);

    if constexpr (std::is_same_v<Konteineris, std::vector<Studentas>>) {
        baitai += (c.capacity() - c.size()) * sizeof(Studentas);  // nepanaudota talpa
    } else if constexpr (std::is_same_v<Konteineris, std::list<Studentas>>) {
        baitai += c.size() * 2 * sizeof(void*);  // kiekvieno mazgo rodykles i kaimynus
    }
    // std::deque: elementai blokuose, papildomos sanaudos nedideles (bloku zemelapis)
    return baitai;
}

#endif
