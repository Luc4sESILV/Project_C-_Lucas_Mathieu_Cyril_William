#pragma once

#include "AmericanOption.h"

class AmericanCallOption : public AmericanOption {
public:
    AmericanCallOption(double expiry, double strike);

    double payoff(double z) const override;

private:
    double _strike;
};
