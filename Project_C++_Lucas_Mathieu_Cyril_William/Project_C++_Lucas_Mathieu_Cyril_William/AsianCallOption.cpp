#include "AsianCallOption.h"

#include <stdexcept>

AsianCallOption::AsianCallOption(const std::vector<double>& timeSteps, double strike)
    : AsianOption(timeSteps), _strike(strike)
{
    if (strike < 0.0) {
        throw std::invalid_argument("AsianCallOption: strike must be nonnegative");
    }
}

double AsianCallOption::payoff(double z) const
{
    if (z >= _strike) {
        return z - _strike;
    }
    return 0.0;
}
