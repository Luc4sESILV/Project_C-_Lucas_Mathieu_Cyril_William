#include "PutOption.h"

PutOption::PutOption(double expiry, double strike)
    : EuropeanVanillaOption(expiry, strike)
{
}

double PutOption::payoff(double z) const
{
    double strike = getStrike();
    if (strike >= z) {
        return strike - z;
    }
    return 0.0;
}

PutOption::optionType PutOption::GetOptionType() const
{
    return optionType::put;
}
