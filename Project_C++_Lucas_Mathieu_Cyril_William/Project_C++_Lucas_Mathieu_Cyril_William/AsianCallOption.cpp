#include "AsianCallOption.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

AsianCallOption::AsianCallOption(std::vector<double> time_steps, double strike)
    : AsianOption(std::move(time_steps)), _strike(strike) {
    if (!std::isfinite(strike) || strike < 0.0) {
        throw std::invalid_argument("Strike must be finite and nonnegative");
    }
}

double AsianCallOption::payoff(double z) const {
    return std::max(z - _strike, 0.0);
}
