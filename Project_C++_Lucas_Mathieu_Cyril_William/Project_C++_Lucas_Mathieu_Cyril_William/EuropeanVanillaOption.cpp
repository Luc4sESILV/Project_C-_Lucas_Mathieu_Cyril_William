
#include "EuropeanVanillaOption.h"
#include <cmath>
#include <stdexcept>

EuropeanVanillaOption::EuropeanVanillaOption(double expiry, double strike)
    : Option(expiry), _strike(strike) {

    if (!std::isfinite(strike) || strike < 0) {
        throw std::invalid_argument("Strike must be finite and nonnegative");
    }
}

double EuropeanVanillaOption::getStrike() const {
    return _strike;
}
