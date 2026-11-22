#ifndef LAIKMATIS_H
#define LAIKMATIS_H

#include <chrono>

// Paprastas laikmatis spartos matavimams
class Laikmatis {
private:
    using Laikrodis = std::chrono::steady_clock;
    Laikrodis::time_point pradzia_;

public:
    Laikmatis() : pradzia_(Laikrodis::now()) {}
    void is_naujo() { pradzia_ = Laikrodis::now(); }
    double sekundes() const {
        return std::chrono::duration<double>(Laikrodis::now() - pradzia_).count();
    }
};

#endif
