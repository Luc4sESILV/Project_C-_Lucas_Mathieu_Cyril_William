#include "EuropeanDigitalOption.h"

#include <cmath>
#include <stdexcept>

EuropeanDigitalOption::EuropeanDigitalOption(double expiry, double strike)
    : Option(expiry), _strike(strike) {
    if (!std::isfinite(strike) || strike < 0.0) {
        throw std::invalid_argument("Strike must be finite and nonnegative");
    }
}

double EuropeanDigitalOption::getStrike() const {
    return _strike;
}
