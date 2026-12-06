#include "BlackScholesPricer.h"
#include <cmath>

BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility)
    : option(option), asset_price(asset_price), interest_rate(interest_rate), volatility(volatility) {
}

double norm_cdf(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double BlackScholesPricer::operator()() const{

    double price;
    double S = asset_price;
    double r = interest_rate;
    double v = volatility;
    double T = option->getExpiry();
    double K = option->_strike;

    // Calcul de d1 et d2

    double d1 = (std::log(S / K) + ((r + 0.5 * v * v) * T)) / (v * std::sqrt(T));
    double d2 = d1 - v * std::sqrt(T);

    

    if (option->GetOptionType() == optionType::call)
    {
        price = S * norm_cdf(d1) - K * std::exp(-r * T) * norm_cdf(d2);
    }
    else
    {
        price = K * std::exp(-r * T) * norm_cdf(-d2) - S * norm_cdf(-d1);
    }
    return price;

    double BlackScholesPricer::delta() const {

        double delta;
        double S = asset_price;
        double r = interest_rate;
        double v = volatility;
        double T = option->getExpiry();
        double K = option->_strike;

        // Calcul de d1 et d2

        double d1 = (std::log(S / K) + ((r + 0.5 * v * v) * T)) / (v * std::sqrt(T));
        
        if (option->GetOptionType() == optionType::call)
        {
            delta = norm_cdf(d1);
        }
        else
        {
            delta = norm_cdf(d1)-1;
        }
        return delta;
    }
}