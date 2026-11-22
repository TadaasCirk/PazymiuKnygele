#include "Atmintis.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <psapi.h>
#else
#include <fstream>
#endif

std::size_t procesoAtmintis() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS_EX pmc{};
    if (GetProcessMemoryInfo(GetCurrentProcess(),
                             reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc), sizeof(pmc)))
        return static_cast<std::size_t>(pmc.PrivateUsage);
    return 0;
#else
    std::ifstream in("/proc/self/status");
    std::string zodis;
    while (in >> zodis) {
        if (zodis == "VmRSS:") {
            std::size_t kb = 0;
            in >> kb;
            return kb * 1024;
        }
    }
    return 0;
#endif
}
