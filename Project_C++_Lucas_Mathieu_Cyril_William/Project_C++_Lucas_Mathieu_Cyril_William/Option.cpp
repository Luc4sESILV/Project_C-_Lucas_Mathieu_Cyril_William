
#include "Option.h"
#include <cmath>
#include <stdexcept>

Option::Option(double expiry) : _expiry(expiry) {
    if (!std::isfinite(expiry) || expiry < 0) {
        throw std::invalid_argument("Expiry must be finite and nonnegative");
    }
}

double Option::getExpiry() const {
    return _expiry;
}

double Option::payoffPath(std::vector<double> path) const {
    if (path.empty()) {
        throw std::invalid_argument("A payoff path must not be empty");
    }
    return payoff(path.back());
}

bool Option::isAsianOption() const {
    return false;
}

bool Option::isAmericanOption() const {
    return false;
}
