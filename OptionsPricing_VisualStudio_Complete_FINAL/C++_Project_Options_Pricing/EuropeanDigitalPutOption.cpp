#include "EuropeanDigitalPutOption.h"

EuropeanDigitalPutOption::EuropeanDigitalPutOption(double expiry, double strike)
    : EuropeanDigitalOption(expiry, strike)
{
}

double EuropeanDigitalPutOption::payoff(double z) const
{
    if (z <= getStrike()) {
        return 1.0;
    }
    return 0.0;
}

EuropeanDigitalPutOption::optionType EuropeanDigitalPutOption::GetOptionType() const
{
    return optionType::put;
}
