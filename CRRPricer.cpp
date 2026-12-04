#include "CRRPricer.h"

#include <cmath>
#include <stdexcept>

CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
                     double up, double down, double interest_rate)
    : _option(option), _depth(depth), _asset_price(asset_price),
      _up(up), _down(down), _interest_rate(interest_rate),
      _probability(0.0), _computed(false) {
    if (_option == nullptr) {
        throw std::invalid_argument("Option pointer must not be null");
    }
    if (_depth < 0) {
        throw std::invalid_argument("Depth must be nonnegative");
    }
    if (!std::isfinite(_asset_price) || _asset_price <= 0.0) {
        throw std::invalid_argument("Asset price must be finite and positive");
    }
    if (!std::isfinite(_up) || !std::isfinite(_down) ||
        !std::isfinite(_interest_rate)) {
        throw std::invalid_argument("CRR returns must be finite");
    }
    if (!(-1.0 < _down && _down < _interest_rate && _interest_rate < _up)) {
        throw std::invalid_argument("CRR requires -1 < D < R < U (no arbitrage)");
    }

    // Long double reduces cancellation/overflow in the intermediate ratio.
    _probability = static_cast<double>(
        (static_cast<long double>(_interest_rate) - _down) /
        (static_cast<long double>(_up) - _down));
    if (!(_probability > 0.0 && _probability < 1.0)) {
        throw std::overflow_error("Risk-neutral probability lost precision");
    }
    _tree.setDepth(_depth);
}

double CRRPricer::assetPrice(int n, int i) const {
    const long double price = static_cast<long double>(_asset_price) *
        std::pow(1.0L + _up, i) * std::pow(1.0L + _down, n - i);
    const double result = static_cast<double>(price);
    if (!std::isfinite(result) || result <= 0.0) {
        throw std::overflow_error("Stock node is outside the numeric range");
    }
    return result;
}

void CRRPricer::compute() {
    _computed = false;

    // Terminal conditions: H(N, i) = h(S(N, i)).
    for (int i = 0; i <= _depth; ++i) {
        const double value = _option->payoff(assetPrice(_depth, i));
        if (!std::isfinite(value)) {
            throw std::overflow_error("Payoff is not finite");
        }
        _tree.setNode(_depth, i, value);
    }

    // i counts UP moves: the up child is (n+1, i+1).
    for (int n = _depth - 1; n >= 0; --n) {
        for (int i = 0; i <= n; ++i) {
            const double value =
                (_probability * _tree.getNode(n + 1, i + 1) +
                 (1.0 - _probability) * _tree.getNode(n + 1, i)) /
                (1.0 + _interest_rate);
            if (!std::isfinite(value)) {
                throw std::overflow_error("CRR price is not finite");
            }
            _tree.setNode(n, i, value);
        }
    }
    _computed = true;
}

double CRRPricer::get(int n, int i) {
    if (!_computed) {
        compute();
    }
    return _tree.getNode(n, i);
}

double CRRPricer::closedFormPrice() const {
    // N=0: there is only the root, no probability or discounting needed.
    if (_depth == 0) {
        const double value = _option->payoff(_asset_price);
        if (!std::isfinite(value)) {
            throw std::overflow_error("Payoff is not finite");
        }
        return value;
    }

    const long double N = static_cast<long double>(_depth);
    const long double q = static_cast<long double>(_probability);
    const long double logQ = std::log(q);
    const long double logOneMinusQ = std::log1p(-q);
    const long double logDiscount = -N * std::log1p(
        static_cast<long double>(_interest_rate));
    const long double logFactorialN = std::lgamma(N + 1.0L);
    long double sum = 0.0L;

    for (int i = 0; i <= _depth; ++i) {
        const long double k = static_cast<long double>(i);
        // log(C(N,i)) avoids explicitly computing factorials.
        const long double logWeight =
            logFactorialN - std::lgamma(k + 1.0L) -
            std::lgamma(N - k + 1.0L) + k * logQ +
            (N - k) * logOneMinusQ + logDiscount;
        const double payoff = _option->payoff(assetPrice(_depth, i));
        if (!std::isfinite(payoff)) {
            throw std::overflow_error("Payoff is not finite");
        }
        sum += std::exp(logWeight) * static_cast<long double>(payoff);
    }

    const double result = static_cast<double>(sum);
    if (!std::isfinite(result)) {
        throw std::overflow_error("Closed-form CRR price is not finite");
    }
    return result;
}

double CRRPricer::operator()(bool closed_form) {
    if (closed_form) {
        return closedFormPrice();
    }
    if (!_computed) {
        compute();
    }
    return _tree.getNode(0, 0);
}