#include "Option.h"

#include <stdexcept>

Option::Option(double expiry)
    : _expiry(expiry)
{
}

double Option::getExpiry() const
{
    return _expiry;
}

double Option::payoffPath(const std::vector<double>& path) const
{
    if (path.empty()) {
        throw std::invalid_argument("Option::payoffPath: empty path");
    }
    return payoff(path.back());
}

bool Option::isAsianOption() const
{
    return false;
}

bool Option::isAmericanOption() const
{
    return false;
}
