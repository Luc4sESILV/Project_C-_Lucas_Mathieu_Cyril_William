#include "AmericanCallOption.h"

#include <stdexcept>

AmericanCallOption::AmericanCallOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike)
{
    if (strike < 0.0) {
        throw std::invalid_argument("AmericanCallOption: strike must be nonnegative");
    }
}

double AmericanCallOption::payoff(double z) const
{
    if (z >= _strike) {
        return z - _strike;
    }
    return 0.0;
}
