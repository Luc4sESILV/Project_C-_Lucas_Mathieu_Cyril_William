#ifndef EUROPEAN_DIGITAL_OPTION_H
#define EUROPEAN_DIGITAL_OPTION_H

#include "Option.h"
#include "OptionType.h"

class EuropeanDigitalOption : public Option {
    friend class BlackScholesPricer;

private:
    double _strike;

public:
    EuropeanDigitalOption(double expiry, double strike);
    double getStrike() const;
    virtual optionType GetOptionType() const = 0;
};

#endif
