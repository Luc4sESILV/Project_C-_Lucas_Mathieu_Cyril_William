#pragma once

#include "Option.h"
#include "OptionType.h"

class EuropeanDigitalOption : public Option {
public:
    using optionType = ::optionType;

    EuropeanDigitalOption(double expiry, double strike);
    virtual ~EuropeanDigitalOption() {}

    virtual optionType GetOptionType() const = 0;

protected:
    double getStrike() const;

private:
    double _strike;

    friend class BlackScholesPricer;
};
