
#ifndef CALL_OPTION_H
#define CALL_OPTION_H

#include "EuropeanVanillaOption.h"

class CallOption : public EuropeanVanillaOption {

public:
    // Constructor
    CallOption(double expiry, double strike);

    // Payoff implementation
    double payoff(double z) const override;

    // Option type
    optionType GetOptionType() const override;
};

#endif
