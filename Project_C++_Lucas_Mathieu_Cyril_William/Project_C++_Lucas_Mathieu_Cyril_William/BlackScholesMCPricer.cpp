#include "BlackScholesMCPricer.h"

#include <cmath>
#include <stdexcept>

#include "AsianOption.h"
#include "MT.h"

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price,
                                           double interest_rate, double volatility)
    : _option(option), _initial_price(initial_price), _interest_rate(interest_rate),
      _volatility(volatility), _nbPaths(0), _sum(0.0), _sumSquares(0.0)
{
    if (option == nullptr) {
        throw std::invalid_argument("BlackScholesMCPricer: null option");
    }
    if (option->isAmericanOption()) {
        throw std::invalid_argument("BlackScholesMCPricer: American options are not supported");
    }
    if (initial_price <= 0.0) {
        throw std::invalid_argument("BlackScholesMCPricer: initial price must be positive");
    }
    if (volatility <= 0.0) {
        throw std::invalid_argument("BlackScholesMCPricer: volatility must be positive");
    }
    if (option->getExpiry() <= 0.0) {
        throw std::invalid_argument("BlackScholesMCPricer: expiry must be positive");
    }

    if (option->isAsianOption()) {
        AsianOption* asian = dynamic_cast<AsianOption*>(option);
        if (asian == nullptr) {
            throw std::invalid_argument("BlackScholesMCPricer: invalid Asian option");
        }
        _timeSteps = asian->getTimeSteps();
    } else {
        _timeSteps.push_back(option->getExpiry());
    }
}

int BlackScholesMCPricer::getNbPaths() const
{
    return _nbPaths;
}

void BlackScholesMCPricer::generate(int nb_paths)
{
    if (nb_paths < 0) {
        throw std::invalid_argument("BlackScholesMCPricer: nb_paths must be nonnegative");
    }

    double discount = std::exp(-_interest_rate * _option->getExpiry());
    int m = static_cast<int>(_timeSteps.size());
    std::vector<double> path(m);   // trajectoire courante, reutilisee a chaque tirage

    for (int p = 0; p < nb_paths; ++p) {
        double previousTime = 0.0;
        double previousPrice = _initial_price;

        for (int k = 0; k < m; ++k) {
            double dt = _timeSteps[k] - previousTime;
            double z = MT::rand_norm();
            double price = previousPrice * std::exp((_interest_rate - 0.5 * _volatility * _volatility) * dt
                                                    + _volatility * std::sqrt(dt) * z);
            path[k] = price;
            previousTime = _timeSteps[k];
            previousPrice = price;
        }

        double value = discount * _option->payoffPath(path);
        _sum += value;
        _sumSquares += value * value;
    }

    _nbPaths += nb_paths;
}

double BlackScholesMCPricer::operator()() const
{
    if (_nbPaths == 0) {
        throw std::logic_error("BlackScholesMCPricer: no path generated, price is undefined");
    }
    return _sum / _nbPaths;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const
{
    if (_nbPaths < 2) {
        throw std::logic_error("BlackScholesMCPricer: at least 2 paths are needed for a confidence interval");
    }
    double n = static_cast<double>(_nbPaths);
    double mean = _sum / n;
    double variance = (_sumSquares - n * mean * mean) / (n - 1.0);
    if (variance < 0.0) {
        variance = 0.0;   // protection contre les erreurs d'arrondi
    }
    double halfWidth = 1.96 * std::sqrt(variance / n);

    std::vector<double> interval;
    interval.push_back(mean - halfWidth);
    interval.push_back(mean + halfWidth);
    return interval;
}
