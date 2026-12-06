#ifndef BLACK_SCHOLES_PRICER_H
#define BLACK_SCHOLES_PRICER_H

#include "EuropeanVanillaOption.h"

class BlackScholesPricer {
private:
    EuropeanVanillaOption* option; // Stocké par pointeur car la classe est abstraite
    double asset_price;
    double interest_rate;
    double volatility;

public:
    BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility);


    double operator()() const;

    double delta() const;

};

#endif