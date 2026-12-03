
#ifndef PUT_OPTION_H
#define PUT_OPTION_H

#include "EuropeanVanillaOption.h"

class PutOption : public EuropeanVanillaOption {

public:
    // Constructor
    PutOption(double expiry, double strike);

    // Payoff implementation
    double payoff(double z) const override;

    // Option type
    optionType GetOptionType() const override;
};

#endif
