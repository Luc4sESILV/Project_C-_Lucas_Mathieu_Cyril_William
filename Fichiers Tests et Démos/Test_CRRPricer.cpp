#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>

#include "BlackScholesPricer.h"
#include "CRRPricer.h"
#include "CallOption.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"
#include "PutOption.h"
#include "TestUtils.h"
#include "Tests.h"

namespace {

// Option "identite" : payoff(z) = z. Son prix actualise doit valoir S0 (martingale).
class IdentityOption : public Option {
public:
    explicit IdentityOption(double expiry) : Option(expiry) {}
    double payoff(double z) const override { return z; }
};

// Option "zero-coupon" : payoff = 1. Son prix doit valoir (1+R)^{-N}.
class ConstantOption : public Option {
public:
    explicit ConstantOption(double expiry) : Option(expiry) {}
    double payoff(double) const override { return 1.0; }
};

const double S0 = 100.0;
const double U = 0.10;
const double D = -0.10;
const double R = 0.05;   // q = (R - D) / (U - D) = 0.75

} // namespace

void runCRRPricerTests()
{
    testSection("CRR : arbre N=2 calcule a la main (S0=100, U=10%, D=-10%, R=5%, q=0.75)");

    CallOption call(1.0, 100.0);
    PutOption put(1.0, 100.0);
    EuropeanDigitalCallOption digitalCall(1.0, 100.0);
    EuropeanDigitalPutOption digitalPut(1.0, 100.0);

    CRRPricer pCall(&call, 2, S0, U, D, R);
    checkClose(pCall.get(2, 0), 0.0, 1e-12, "Call : H(2,0) = 0   (S = 81)");
    checkClose(pCall.get(2, 1), 0.0, 1e-12, "Call : H(2,1) = 0   (S = 99)");
    checkClose(pCall.get(2, 2), 21.0, 1e-12, "Call : H(2,2) = 21  (S = 121)");
    checkClose(pCall.get(1, 0), 0.0, 1e-12, "Call : H(1,0) = 0");
    checkClose(pCall.get(1, 1), 15.0, 1e-12, "Call : H(1,1) = 0.75 * 21 / 1.05 = 15");
    checkClose(pCall(), 10.714286, 1e-6, "Call : prix H(0,0) = 10.714286");
    checkClose(pCall(true), 10.714286, 1e-6, "Call : formule fermee = 10.714286");

    CRRPricer pPut(&put, 2, S0, U, D, R);
    checkClose(pPut.get(2, 0), 19.0, 1e-12, "Put : H(2,0) = 19");
    checkClose(pPut.get(2, 1), 1.0, 1e-12, "Put : H(2,1) = 1");
    checkClose(pPut.get(2, 2), 0.0, 1e-12, "Put : H(2,2) = 0");
    checkClose(pPut.get(1, 0), 5.238095, 1e-6, "Put : H(1,0) = 5.238095");
    checkClose(pPut.get(1, 1), 0.238095, 1e-6, "Put : H(1,1) = 0.238095");
    checkClose(pPut(), 1.417234, 1e-6, "Put : prix H(0,0) = 1.417234");
    checkClose(pPut(true), 1.417234, 1e-6, "Put : formule fermee = 1.417234");

    CRRPricer pDc(&digitalCall, 2, S0, U, D, R);
    CRRPricer pDp(&digitalPut, 2, S0, U, D, R);
    checkClose(pDc.get(1, 1), 0.714286, 1e-6, "Digital call : H(1,1) = 0.714286");
    checkClose(pDc(), 0.510204, 1e-6, "Digital call : prix = 0.510204");
    checkClose(pDp.get(1, 0), 0.952381, 1e-6, "Digital put : H(1,0) = 0.952381");
    checkClose(pDp(), 0.396825, 1e-6, "Digital put : prix = 0.396825");
    checkClose(pDc() + pDp(), 1.0 / (1.05 * 1.05), 1e-12, "Digital call + put = (1+R)^{-2}");

    CRRPricer pCall3(&call, 3, S0, U, D, R);
    checkClose(pCall3(), 15.306122, 1e-6, "Call N=3 : prix = 15.306122");

    testSection("CRR : formule fermee = recurrence arriere, parite, bornes");

    int depths[6] = { 1, 2, 5, 20, 100, 500 };
    for (int k = 0; k < 6; ++k) {
        int n = depths[k];
        std::string tag = " (N = " + std::to_string(n) + ")";
        CRRPricer a(&call, n, S0, 0.03, -0.02, 0.01);
        CRRPricer b(&put, n, S0, 0.03, -0.02, 0.01);
        CRRPricer c(&digitalCall, n, S0, 0.03, -0.02, 0.01);
        checkClose(a(), a(true), 1e-9 * (1.0 + a()), "Call : recurrence = formule fermee" + tag);
        checkClose(b(), b(true), 1e-9 * (1.0 + b()), "Put : recurrence = formule fermee" + tag);
        checkClose(c(), c(true), 1e-9, "Digital call : recurrence = formule fermee" + tag);
        double discounted = 100.0 / std::pow(1.01, n);
        checkClose(a() - b(), S0 - discounted, 1e-8, "Parite call-put exacte dans l'arbre" + tag);
        check(a() >= 0.0 && a() <= S0, "0 <= call <= S0" + tag);
        check(b() >= 0.0 && b() <= discounted, "0 <= put <= K (1+R)^{-N}" + tag);
    }

    // Prix croissant / decroissant en strike et en sous-jacent
    bool callDecreasingInK = true;
    bool putIncreasingInK = true;
    double previousCall = 1e9, previousPut = -1.0;
    for (int strike = 80; strike <= 120; strike += 5) {
        CallOption c(1.0, strike);
        PutOption p(1.0, strike);
        CRRPricer a(&c, 50, S0, 0.02, -0.02, 0.005);
        CRRPricer b(&p, 50, S0, 0.02, -0.02, 0.005);
        if (a() > previousCall) { callDecreasingInK = false; }
        if (b() < previousPut) { putIncreasingInK = false; }
        previousCall = a();
        previousPut = b();
    }
    check(callDecreasingInK, "Call decroissant en strike");
    check(putIncreasingInK, "Put croissant en strike");

    CRRPricer lowS(&call, 50, 90.0, 0.02, -0.02, 0.005);
    CRRPricer highS(&call, 50, 110.0, 0.02, -0.02, 0.005);
    check(lowS() < highS(), "Call croissant en sous-jacent");

    // Monotonie des valeurs de noeud : call croissant en i, put decroissant en i
    CRRPricer tc(&call, 30, S0, 0.03, -0.02, 0.01);
    CRRPricer tp(&put, 30, S0, 0.03, -0.02, 0.01);
    bool callMonotone = true, putMonotone = true;
    for (int n = 0; n <= 30; ++n) {
        for (int i = 0; i < n; ++i) {
            if (tc.get(n, i + 1) < tc.get(n, i) - 1e-12) { callMonotone = false; }
            if (tp.get(n, i + 1) > tp.get(n, i) + 1e-12) { putMonotone = false; }
        }
    }
    check(callMonotone, "H(n,i) du call croissante en i (le sous-jacent monte)");
    check(putMonotone, "H(n,i) du put decroissante en i");

    testSection("CRR : coherence financiere par des payoffs particuliers");

    IdentityOption identity(1.0);
    ConstantOption constant(1.0);
    int identityDepths[3] = { 1, 10, 100 };
    for (int k = 0; k < 3; ++k) {
        int n = identityDepths[k];
        std::string tag = " (N = " + std::to_string(n) + ")";
        CRRPricer id(&identity, n, S0, 0.03, -0.02, 0.01);
        CRRPricer cst(&constant, n, S0, 0.03, -0.02, 0.01);
        checkClose(id(), S0, 1e-8, "Payoff identite : prix = S0 (martingale actualisee)" + tag);
        checkClose(cst(), 1.0 / std::pow(1.01, n), 1e-12, "Payoff constant 1 : prix = (1+R)^{-N}" + tag);
    }
    CRRPricer idBS(&identity, 200, S0, 0.05, 0.2);
    CRRPricer cstBS(&constant, 200, S0, 0.05, 0.2);
    checkClose(idBS(), S0, 1e-8, "Constructeur Black-Scholes : payoff identite -> S0");
    checkClose(cstBS(), std::exp(-0.05), 1e-12, "Constructeur Black-Scholes : payoff 1 -> e^{-rT}");

    testSection("CRR : cas particuliers et methodes");

    CallOption itmCall(1.0, 90.0);
    CRRPricer depthZero(&itmCall, 0, S0, U, D, R);
    checkClose(depthZero(), 10.0, 1e-12, "N = 0 : prix = payoff(S0)");
    checkClose(depthZero(true), 10.0, 1e-12, "N = 0 : formule fermee = payoff(S0)");

    CRRPricer lazy(&call, 10, S0, U, D, R);
    double viaGet = lazy.get(0, 0);   // get() sans compute() prealable
    CRRPricer viaCompute(&call, 10, S0, U, D, R);
    viaCompute.compute();
    checkClose(viaGet, viaCompute(), 1e-12, "get() declenche le calcul si necessaire");
    double first = viaCompute();
    viaCompute.compute();
    checkClose(viaCompute(), first, 1e-15, "compute() est idempotent");
    checkClose(lazy(false), lazy(), 1e-15, "operator()(false) = operator()()");
    checkClose(lazy.get(0, 0), lazy(), 1e-15, "get(0,0) = operator()()");

    CHECK_THROWS(pCall.get(3, 0), std::out_of_range, "get(n > N) : indice invalide");
    CHECK_THROWS(pCall.get(1, 2), std::out_of_range, "get(i > n) : indice invalide");
    CHECK_THROWS(pCall.get(-1, 0), std::out_of_range, "get(n < 0) : indice invalide");

    testSection("CRR : constructeur Black-Scholes (U, D, R deduits de r et sigma)");

    double r = 0.05, sigma = 0.2, T = 1.0;
    int n = 50;
    double h = T / n;
    double up = std::exp((r + 0.5 * sigma * sigma) * h + sigma * std::sqrt(h)) - 1.0;
    double down = std::exp((r + 0.5 * sigma * sigma) * h - sigma * std::sqrt(h)) - 1.0;
    double rate = std::exp(r * h) - 1.0;
    CRRPricer viaBS(&call, n, S0, r, sigma);
    CRRPricer explicitParams(&call, n, S0, up, down, rate);
    checkClose(viaBS(), explicitParams(), 1e-12, "U, D, R du sujet : prix identique au constructeur explicite");
    check(down < rate && rate < up, "Les parametres deduits verifient D < R < U");

    BlackScholesPricer bsCall(&call, S0, r, sigma);
    PutOption put1(T, 100.0);
    BlackScholesPricer bsPut(&put1, S0, r, sigma);
    CRRPricer crrCall(&call, 2000, S0, r, sigma);
    CRRPricer crrPut(&put1, 2000, S0, r, sigma);
    checkClose(crrCall(), bsCall(), 1e-3, "N = 2000 : CRR call proche de Black-Scholes");
    checkClose(crrPut(), bsPut(), 1e-3, "N = 2000 : CRR put proche de Black-Scholes");
    checkClose(crrCall(true), bsCall(), 1e-3, "N = 2000 : formule fermee CRR proche de Black-Scholes");

    double previousError = 1e9;
    bool errorShrinks = true;
    int coarse[3] = { 10, 100, 2000 };
    for (int k = 0; k < 3; ++k) {
        CRRPricer a(&call, coarse[k], S0, r, sigma);
        double error = std::fabs(a() - bsCall());
        if (error > previousError) { errorShrinks = false; }
        previousError = error;
    }
    check(errorShrinks, "L'erreur diminue de N=10 a N=100 puis N=2000");

    EuropeanDigitalCallOption dc(T, 100.0);
    BlackScholesPricer bsDc(&dc, S0, r, sigma);
    CRRPricer crrDc(&dc, 2000, S0, r, sigma);
    checkClose(crrDc(), bsDc(), 1e-2, "Digital call : CRR (N=2000) proche de Black-Scholes");

    testSection("CRR : validation des parametres");

    CallOption expiryZero(0.0, 100.0);
    CHECK_THROWS(CRRPricer bad(&call, 3, S0, 0.10, -0.05, 0.10), std::invalid_argument, "Arbitrage : R = U refuse");
    CHECK_THROWS(CRRPricer bad(&call, 3, S0, 0.10, -0.05, 0.20), std::invalid_argument, "Arbitrage : R > U refuse");
    CHECK_THROWS(CRRPricer bad(&call, 3, S0, 0.10, -0.05, -0.05), std::invalid_argument, "Arbitrage : R = D refuse");
    CHECK_THROWS(CRRPricer bad(&call, 3, S0, 0.10, -0.05, -0.10), std::invalid_argument, "Arbitrage : R < D refuse");
    CHECK_THROWS(CRRPricer bad(&call, 3, S0, -0.05, 0.10, 0.0), std::invalid_argument, "U <= D refuse");
    CHECK_THROWS(CRRPricer bad(&call, 3, S0, 0.10, -1.0, 0.0), std::invalid_argument, "D <= -1 refuse");
    CHECK_THROWS(CRRPricer bad(&call, 3, 0.0, 0.10, -0.05, 0.02), std::invalid_argument, "Sous-jacent nul refuse");
    CHECK_THROWS(CRRPricer bad(&call, 3, -1.0, 0.10, -0.05, 0.02), std::invalid_argument, "Sous-jacent negatif refuse");
    CHECK_THROWS(CRRPricer bad(&call, -1, S0, 0.10, -0.05, 0.02), std::invalid_argument, "Profondeur negative refusee");
    CHECK_THROWS(CRRPricer bad(nullptr, 3, S0, 0.10, -0.05, 0.02), std::invalid_argument, "Option nulle refusee");
    CHECK_NO_THROW(CRRPricer ok(&call, 3, S0, 0.10, -0.05, 0.0), "R = 0 strictement entre D et U : accepte");
    CHECK_NO_THROW(CRRPricer ok(&call, 3, S0, 0.10, -0.05, -0.02), "R negatif entre D et U : accepte");

    CHECK_THROWS(CRRPricer bad(&call, 0, S0, 0.05, 0.2), std::invalid_argument, "Constructeur BS : profondeur 0 refusee");
    CHECK_THROWS(CRRPricer bad(&call, -5, S0, 0.05, 0.2), std::invalid_argument, "Constructeur BS : profondeur negative refusee");
    CHECK_THROWS(CRRPricer bad(&call, 10, S0, 0.05, 0.0), std::invalid_argument, "Constructeur BS : volatilite nulle refusee");
    CHECK_THROWS(CRRPricer bad(&call, 10, S0, 0.05, -0.2), std::invalid_argument, "Constructeur BS : volatilite negative refusee");
    CHECK_THROWS(CRRPricer bad(&expiryZero, 10, S0, 0.05, 0.2), std::invalid_argument, "Constructeur BS : echeance nulle refusee");
    CHECK_THROWS(CRRPricer bad(nullptr, 10, S0, 0.05, 0.2), std::invalid_argument, "Constructeur BS : option nulle refusee");
    CHECK_THROWS(CRRPricer bad(&call, 10, 0.0, 0.05, 0.2), std::invalid_argument, "Constructeur BS : sous-jacent nul refuse");
}
