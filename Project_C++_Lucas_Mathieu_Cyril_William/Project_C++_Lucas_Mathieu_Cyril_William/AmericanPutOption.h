#pragma once

#include "AmericanOption.h"

class AmericanPutOption : public AmericanOption {
public:
    AmericanPutOption(double expiry, double strike);

    double payoff(double z) const override;

private:
    double _strike;
};
