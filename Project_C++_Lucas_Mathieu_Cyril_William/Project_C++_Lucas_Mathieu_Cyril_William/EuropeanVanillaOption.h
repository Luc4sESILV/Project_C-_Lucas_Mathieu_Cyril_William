
#ifndef EUROPEAN_VANILLA_OPTION_H
#define EUROPEAN_VANILLA_OPTION_H

#include "Option.h"
#include "OptionType.h"

class EuropeanVanillaOption : public Option {

    friend class BlackScholesPricer;

private:
    double _strike;

public:
    // Constructor
    EuropeanVanillaOption(double expiry, double strike);

    // Getter
    double getStrike() const;

    // Pure virtual method
    virtual optionType GetOptionType() const = 0;
};

#endif

