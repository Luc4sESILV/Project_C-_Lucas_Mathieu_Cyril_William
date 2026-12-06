#ifndef EUROPEAN_DIGITAL_PUT_OPTION_H
#define EUROPEAN_DIGITAL_PUT_OPTION_H

#include "EuropeanDigitalOption.h"

class EuropeanDigitalPutOption : public EuropeanDigitalOption {
public:
    EuropeanDigitalPutOption(double expiry, double strike);
    double payoff(double z) const override;
    optionType GetOptionType() const override;
};

#endif
