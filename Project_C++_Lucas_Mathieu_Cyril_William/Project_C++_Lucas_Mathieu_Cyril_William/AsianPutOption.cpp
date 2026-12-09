#include "AsianPutOption.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

AsianPutOption::AsianPutOption(std::vector<double> time_steps, double strike)
    : AsianOption(std::move(time_steps)), _strike(strike) {
    if (!std::isfinite(strike) || strike < 0.0) {
        throw std::invalid_argument("Strike must be finite and nonnegative");
    }
}

double AsianPutOption::payoff(double z) const {
    return std::max(_strike - z, 0.0);
}
