#pragma once

#include "Option.h"
#include "OptionType.h"

class EuropeanVanillaOption : public Option {
public:
    using optionType = ::optionType;

    EuropeanVanillaOption(double expiry, double strike);
    virtual ~EuropeanVanillaOption() {}

    virtual optionType GetOptionType() const = 0;

protected:
    double getStrike() const;

private:
    double _strike;

    friend class BlackScholesPricer;
};
