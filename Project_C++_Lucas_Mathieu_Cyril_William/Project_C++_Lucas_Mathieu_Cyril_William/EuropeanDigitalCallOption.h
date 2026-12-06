#ifndef EUROPEAN_DIGITAL_CALL_OPTION_H
#define EUROPEAN_DIGITAL_CALL_OPTION_H

#include "EuropeanDigitalOption.h"

class EuropeanDigitalCallOption : public EuropeanDigitalOption {
public:
    EuropeanDigitalCallOption(double expiry, double strike);
    double payoff(double z) const override;
    optionType GetOptionType() const override;
};

#endif
