#pragma once

#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"

class BlackScholesPricer {
public:
    BlackScholesPricer(EuropeanVanillaOption* option, double asset_price,
                       double interest_rate, double volatility);
    BlackScholesPricer(EuropeanDigitalOption* option, double asset_price,
                       double interest_rate, double volatility);

    double operator()() const;
    double delta() const;

private:
    double _expiry;
    double _strike;
    bool _isCall;
    bool _isDigital;
    double _asset_price;
    double _interest_rate;
    double _volatility;
};
