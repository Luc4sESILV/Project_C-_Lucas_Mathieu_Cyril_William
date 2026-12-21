#include "AsianPutOption.h"

#include <stdexcept>

AsianPutOption::AsianPutOption(const std::vector<double>& timeSteps, double strike)
    : AsianOption(timeSteps), _strike(strike)
{
    if (strike < 0.0) {
        throw std::invalid_argument("AsianPutOption: strike must be nonnegative");
    }
}

double AsianPutOption::payoff(double z) const
{
    if (_strike >= z) {
        return _strike - z;
    }
    return 0.0;
}
