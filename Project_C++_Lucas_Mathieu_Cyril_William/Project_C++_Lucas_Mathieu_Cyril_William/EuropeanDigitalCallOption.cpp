#include "EuropeanDigitalCallOption.h"

EuropeanDigitalCallOption::EuropeanDigitalCallOption(double expiry, double strike)
    : EuropeanDigitalOption(expiry, strike) {
}

double EuropeanDigitalCallOption::payoff(double z) const {
    return z >= getStrike() ? 1.0 : 0.0;
}

optionType EuropeanDigitalCallOption::GetOptionType() const {
    return optionType::call;
}
