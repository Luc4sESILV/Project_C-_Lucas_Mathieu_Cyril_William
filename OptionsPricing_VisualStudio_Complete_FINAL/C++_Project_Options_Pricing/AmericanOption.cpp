#include "AmericanOption.h"

#include <stdexcept>

AmericanOption::AmericanOption(double expiry)
    : Option(expiry)
{
    if (expiry < 0.0) {
        throw std::invalid_argument("AmericanOption: expiry must be nonnegative");
    }
}

bool AmericanOption::isAmericanOption() const
{
    return true;
}
