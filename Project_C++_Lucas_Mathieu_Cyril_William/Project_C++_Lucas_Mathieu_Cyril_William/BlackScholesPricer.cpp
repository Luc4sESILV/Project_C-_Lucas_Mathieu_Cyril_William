#include "BlackScholesPricer.h"

#include <cmath>
#include <stdexcept>

namespace {

const double PI = 3.14159265358979323846;

// Fonction de repartition de la loi normale centree reduite.
double normCdf(double x)
{
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

// Densite de la loi normale centree reduite.
double normPdf(double x)
{
    return std::exp(-0.5 * x * x) / std::sqrt(2.0 * PI);
}

double computeD1(double S, double K, double r, double sigma, double T)
{
    return (std::log(S / K) + (r + 0.5 * sigma * sigma) * T) / (sigma * std::sqrt(T));
}

void checkMarketData(double asset_price, double volatility, double expiry)
{
    if (asset_price <= 0.0) {
        throw std::invalid_argument("BlackScholesPricer: asset price must be positive");
    }
    if (volatility <= 0.0) {
        throw std::invalid_argument("BlackScholesPricer: volatility must be positive");
    }
    if (expiry <= 0.0) {
        throw std::invalid_argument("BlackScholesPricer: expiry must be positive");
    }
}

} // namespace

BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price,
                                       double interest_rate, double volatility)
    : _expiry(0.0), _strike(0.0), _isCall(true), _isDigital(false),
      _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility)
{
    if (option == nullptr) {
        throw std::invalid_argument("BlackScholesPricer: null option");
    }
    _expiry = option->getExpiry();
    _strike = option->_strike;
    _isCall = (option->GetOptionType() == EuropeanVanillaOption::optionType::call);
    checkMarketData(asset_price, volatility, _expiry);
}

BlackScholesPricer::BlackScholesPricer(EuropeanDigitalOption* option, double asset_price,
                                       double interest_rate, double volatility)
    : _expiry(0.0), _strike(0.0), _isCall(true), _isDigital(true),
      _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility)
{
    if (option == nullptr) {
        throw std::invalid_argument("BlackScholesPricer: null option");
    }
    _expiry = option->getExpiry();
    _strike = option->_strike;
    _isCall = (option->GetOptionType() == EuropeanDigitalOption::optionType::call);
    checkMarketData(asset_price, volatility, _expiry);
}

double BlackScholesPricer::operator()() const
{
    double d1 = computeD1(_asset_price, _strike, _interest_rate, _volatility, _expiry);
    double d2 = d1 - _volatility * std::sqrt(_expiry);
    double discount = std::exp(-_interest_rate * _expiry);

    if (_isDigital) {
        if (_isCall) {
            return discount * normCdf(d2);
        }
        return discount * normCdf(-d2);
    }

    if (_isCall) {
        return _asset_price * normCdf(d1) - _strike * discount * normCdf(d2);
    }
    return _strike * discount * normCdf(-d2) - _asset_price * normCdf(-d1);
}

double BlackScholesPricer::delta() const
{
    double sqrtT = std::sqrt(_expiry);
    double d1 = computeD1(_asset_price, _strike, _interest_rate, _volatility, _expiry);
    double d2 = d1 - _volatility * sqrtT;

    if (_isDigital) {
        double discount = std::exp(-_interest_rate * _expiry);
        double value = discount * normPdf(d2) / (_asset_price * _volatility * sqrtT);
        if (_isCall) {
            return value;
        }
        return -value;
    }

    if (_isCall) {
        return normCdf(d1);
    }
    return normCdf(d1) - 1.0;
}
