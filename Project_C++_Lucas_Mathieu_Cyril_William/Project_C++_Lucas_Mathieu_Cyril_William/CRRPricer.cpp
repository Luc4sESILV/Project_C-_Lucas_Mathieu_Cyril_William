#include "CRRPricer.h"

#include <cmath>
#include <stdexcept>

namespace {

// Pas de temps h = T / N, apres verification des parametres Black-Scholes.
double bsStep(Option* option, int depth, double volatility)
{
    if (option == nullptr) {
        throw std::invalid_argument("CRRPricer: null option");
    }
    if (depth < 1) {
        throw std::invalid_argument("CRRPricer: depth must be at least 1");
    }
    if (volatility <= 0.0) {
        throw std::invalid_argument("CRRPricer: volatility must be positive");
    }
    if (option->getExpiry() <= 0.0) {
        throw std::invalid_argument("CRRPricer: expiry must be positive");
    }
    return option->getExpiry() / depth;
}

double bsUp(Option* option, int depth, double r, double volatility)
{
    double h = bsStep(option, depth, volatility);
    return std::exp((r + 0.5 * volatility * volatility) * h + volatility * std::sqrt(h)) - 1.0;
}

double bsDown(Option* option, int depth, double r, double volatility)
{
    double h = bsStep(option, depth, volatility);
    return std::exp((r + 0.5 * volatility * volatility) * h - volatility * std::sqrt(h)) - 1.0;
}

double bsRate(Option* option, int depth, double r, double volatility)
{
    double h = bsStep(option, depth, volatility);
    return std::exp(r * h) - 1.0;
}

} // namespace

CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
                     double up, double down, double interest_rate)
    : _option(option), _depth(depth), _asset_price(asset_price),
      _up(up), _down(down), _interest_rate(interest_rate), _computed(false)
{
    if (option == nullptr) {
        throw std::invalid_argument("CRRPricer: null option");
    }
    if (depth < 0) {
        throw std::invalid_argument("CRRPricer: depth must be nonnegative");
    }
    if (asset_price <= 0.0) {
        throw std::invalid_argument("CRRPricer: asset price must be positive");
    }
    if (down <= -1.0 || up <= down) {
        throw std::invalid_argument("CRRPricer: parameters must satisfy U > D > -1");
    }
    // Absence d'arbitrage : D < R < U
    if (!(down < interest_rate && interest_rate < up)) {
        throw std::invalid_argument("CRRPricer: arbitrage opportunity (need D < R < U)");
    }

    _tree.setDepth(depth);
    _exercise.setDepth(depth);
}

CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
                     double r, double volatility)
    : CRRPricer(option, depth, asset_price,
                bsUp(option, depth, r, volatility),
                bsDown(option, depth, r, volatility),
                bsRate(option, depth, r, volatility))
{
}

double CRRPricer::stockPrice(int n, int i) const
{
    return _asset_price * std::pow(1.0 + _up, i) * std::pow(1.0 + _down, n - i);
}

void CRRPricer::compute()
{
    double q = (_interest_rate - _down) / (_up - _down);
    double discount = 1.0 / (1.0 + _interest_rate);
    bool american = _option->isAmericanOption();

    // Pas N : H(N, i) = h(S(N, i)).
    // Pour une option americaine, la valeur de continuation vaut 0 a l'echeance,
    // donc la regle "intrinseque >= continuation" donne un exercice vrai.
    for (int i = 0; i <= _depth; ++i) {
        double intrinsic = _option->payoff(stockPrice(_depth, i));
        _tree.setNode(_depth, i, intrinsic);
        if (american) {
            _exercise.setNode(_depth, i, true);
        }
    }

    // Recurrence arriere
    for (int n = _depth - 1; n >= 0; --n) {
        for (int i = 0; i <= n; ++i) {
            double continuation = discount * (q * _tree.getNode(n + 1, i + 1)
                                              + (1.0 - q) * _tree.getNode(n + 1, i));
            if (american) {
                double intrinsic = _option->payoff(stockPrice(n, i));
                if (intrinsic >= continuation) {
                    _tree.setNode(n, i, intrinsic);
                    _exercise.setNode(n, i, true);
                } else {
                    _tree.setNode(n, i, continuation);
                    _exercise.setNode(n, i, false);
                }
            } else {
                _tree.setNode(n, i, continuation);
            }
        }
    }

    _computed = true;
}

double CRRPricer::get(int n, int i)
{
    if (!_computed) {
        compute();
    }
    return _tree.getNode(n, i);
}

bool CRRPricer::getExercise(int n, int i)
{
    if (!_computed) {
        compute();
    }
    return _exercise.getNode(n, i);
}

double CRRPricer::operator()(bool closed_form)
{
    if (!closed_form) {
        if (!_computed) {
            compute();
        }
        return _tree.getNode(0, 0);
    }

    // La formule fermee n'est valable que pour les options europeennes.
    if (_option->isAmericanOption()) {
        throw std::logic_error("CRRPricer: closed form formula is not valid for American options");
    }

    double q = (_interest_rate - _down) / (_up - _down);
    double sum = 0.0;
    for (int i = 0; i <= _depth; ++i) {
        // Coefficient binomial calcule via lgamma pour eviter les depassements.
        double logWeight = std::lgamma(_depth + 1.0) - std::lgamma(i + 1.0) - std::lgamma(_depth - i + 1.0)
                           + i * std::log(q) + (_depth - i) * std::log(1.0 - q);
        sum += std::exp(logWeight) * _option->payoff(stockPrice(_depth, i));
    }
    return sum / std::pow(1.0 + _interest_rate, _depth);
}
