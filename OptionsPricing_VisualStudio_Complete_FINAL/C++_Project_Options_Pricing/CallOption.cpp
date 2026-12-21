#include "CallOption.h"

CallOption::CallOption(double expiry, double strike)
    : EuropeanVanillaOption(expiry, strike)
{
}

double CallOption::payoff(double z) const
{
    double strike = getStrike();
    if (z >= strike) {
        return z - strike;
    }
    return 0.0;
}

CallOption::optionType CallOption::GetOptionType() const
{
    return optionType::call;
}
