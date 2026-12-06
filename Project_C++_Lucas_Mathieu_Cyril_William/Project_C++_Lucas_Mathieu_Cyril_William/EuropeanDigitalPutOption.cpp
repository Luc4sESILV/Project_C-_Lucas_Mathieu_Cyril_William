#include "EuropeanDigitalPutOption.h"

EuropeanDigitalPutOption::EuropeanDigitalPutOption(double expiry, double strike)
    : EuropeanDigitalOption(expiry, strike) {
}

double EuropeanDigitalPutOption::payoff(double z) const {
    return z <= getStrike() ? 1.0 : 0.0;
}

optionType EuropeanDigitalPutOption::GetOptionType() const {
    return optionType::put;
}
