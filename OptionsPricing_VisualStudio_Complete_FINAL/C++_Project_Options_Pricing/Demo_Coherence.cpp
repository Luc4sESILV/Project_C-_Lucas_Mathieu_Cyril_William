// Demo_Coherence.cpp : demonstration chiffree de la coherence financiere des resultats.
// Chaque section calcule les deux membres d'une relation theorique et affiche un verdict OK / KO
// determine par le programme (rien n'est ecrit "en dur").

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "AmericanCallOption.h"
#include "AmericanPutOption.h"
#include "BlackScholesPricer.h"
#include "BlackScholesMCPricer.h"
#include "AsianCallOption.h"
#include "CRRPricer.h"
#include "CallOption.h"
#include "Demos.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"
#include "PutOption.h"

namespace {

const double S0 = 100.0;
const double RATE = 0.05;
const double SIGMA = 0.2;
const double T = 1.0;

int nbChecks = 0;
int nbOk = 0;

// Option "identite" : payoff(z) = z.  Son prix actualise doit valoir S0.
class IdentityOption : public Option {
public:
    explicit IdentityOption(double expiry) : Option(expiry) {}
    double payoff(double z) const override { return z; }
};

// Option "zero-coupon" : payoff = 1.  Son prix doit valoir (1+R)^(-N).
class ConstantOption : public Option {
public:
    explicit ConstantOption(double expiry) : Option(expiry) {}
    double payoff(double) const override { return 1.0; }
};

// Ecart en notation scientifique (ex. 3.55e-14), plus parlant que 0.000000.
std::string sci(double x)
{
    std::ostringstream oss;
    oss << std::scientific << std::setprecision(2) << x;
    return oss.str();
}

void title(const std::string& text)
{
    std::cout << "\n" << std::string(78, '=') << "\n " << text << "\n" << std::string(78, '=') << "\n";
}

void verdict(bool ok, const std::string& text)
{
    ++nbChecks;
    std::string tag = "KO";
    if (ok) {
        ++nbOk;
        tag = "OK";
    }
    std::cout << "  ==> [" << tag << "] " << text << "\n";
}

// +1 si la suite est strictement croissante, -1 si strictement decroissante, 0 sinon.
int trend(const std::vector<double>& values)
{
    bool up = true, down = true;
    for (std::size_t k = 1; k < values.size(); ++k) {
        if (values[k] <= values[k - 1]) { up = false; }
        if (values[k] >= values[k - 1]) { down = false; }
    }
    if (up) { return 1; }
    if (down) { return -1; }
    return 0;
}

std::string trendName(int t)
{
    if (t > 0) { return "croissant"; }
    if (t < 0) { return "decroissant"; }
    return "non monotone";
}

// ---------------------------------------------------------------------------
void parity()
{
    title("1. PARITE CALL-PUT :  C - P = S - K e^(-rT)   (Black-Scholes)  et  S - K/(1+R)^N  (arbre)");
    std::cout << std::fixed << std::setprecision(6);
    std::cout << std::setw(7) << "K" << std::setw(12) << "Call" << std::setw(12) << "Put" << std::setw(12) << "C - P" << std::setw(14) << "S - K e^(-rT)" << std::setw(14) << "|ecart|" << "\n"
              << std::string(71, '-') << "\n";
    double worst = 0.0;
    for (double strike = 70.0; strike <= 130.0; strike += 10.0) {
        CallOption call(T, strike); PutOption put(T, strike);
        BlackScholesPricer c(&call, S0, RATE, SIGMA), p(&put, S0, RATE, SIGMA);
        double gap = std::fabs((c() - p()) - (S0 - strike * std::exp(-RATE * T)));
        worst = std::max(worst, gap);
        std::cout << std::setw(7) << std::setprecision(0) << strike << std::setprecision(6) << std::setw(12) << c() << std::setw(12) << p()
                  << std::setw(12) << c() - p() << std::setw(14) << S0 - strike * std::exp(-RATE * T) << std::setw(14) << gap << "\n";
    }
    verdict(worst < 1e-10, "Black-Scholes : parite verifiee, ecart max = " + sci(worst));

    std::cout << "\nDans l'arbre (U=+3%, D=-2%, R=+1%, N=50) : relation exacte, sans approximation\n";
    double worstTree = 0.0;
    for (double strike = 80.0; strike <= 120.0; strike += 10.0) {
        CallOption call(T, strike); PutOption put(T, strike);
        CRRPricer c(&call, 50, S0, 0.03, -0.02, 0.01), p(&put, 50, S0, 0.03, -0.02, 0.01);
        double expected = S0 - strike / std::pow(1.01, 50);
        double gap = std::fabs((c() - p()) - expected);
        worstTree = std::max(worstTree, gap);
        std::cout << "  K = " << std::setprecision(0) << strike << std::setprecision(6) << " :  C - P = " << c() - p() << "   S - K/(1+R)^N = " << expected << "\n";
    }
    verdict(worstTree < 1e-9, "Arbre : parite exacte, ecart max = " + sci(worstTree));
}

void bounds()
{
    title("2. BORNES D'ARBITRAGE :  max(S - K e^(-rT), 0) <= C <= S   et   max(K e^(-rT) - S, 0) <= P <= K e^(-rT)");
    std::cout << std::fixed << std::setprecision(4);
    std::cout << std::setw(6) << "K" << std::setw(12) << "borne inf C" << std::setw(10) << "Call" << std::setw(10) << "borne sup" << std::setw(5) << "" << std::setw(12) << "borne inf P"
              << std::setw(10) << "Put" << std::setw(12) << "borne sup" << "\n" << std::string(77, '-') << "\n";
    bool all = true;
    for (double strike = 60.0; strike <= 140.0; strike += 20.0) {
        CallOption call(T, strike); PutOption put(T, strike);
        BlackScholesPricer c(&call, S0, RATE, SIGMA), p(&put, S0, RATE, SIGMA);
        double disc = strike * std::exp(-RATE * T);
        double lowC = std::max(S0 - disc, 0.0), lowP = std::max(disc - S0, 0.0);
        bool ok = (c() >= lowC - 1e-12) && (c() <= S0) && (p() >= lowP - 1e-12) && (p() <= disc);
        all = all && ok;
        std::cout << std::setw(6) << std::setprecision(0) << strike << std::setprecision(4) << std::setw(12) << lowC << std::setw(10) << c() << std::setw(10) << S0 << std::setw(5) << ""
                  << std::setw(12) << lowP << std::setw(10) << p() << std::setw(12) << disc << "\n";
    }
    verdict(all, "Tous les prix sont dans leurs bornes d'arbitrage");
}

void delta()
{
    title("3. DELTA : formule fermee = derivee numerique du prix  (difference centree, h = 0.01)");
    std::cout << std::fixed << std::setprecision(6);
    std::cout << std::setw(7) << "Spot" << std::setw(13) << "Delta call" << std::setw(13) << "numerique" << std::setw(13) << "Delta put" << std::setw(13) << "numerique" << "\n"
              << std::string(59, '-') << "\n";
    CallOption call(T, 100.0); PutOption put(T, 100.0);
    double h = 0.01, worst = 0.0;
    bool inRange = true;
    for (double spot = 80.0; spot <= 120.0; spot += 10.0) {
        BlackScholesPricer c(&call, spot, RATE, SIGMA), p(&put, spot, RATE, SIGMA);
        BlackScholesPricer cu(&call, spot + h, RATE, SIGMA), cd(&call, spot - h, RATE, SIGMA);
        BlackScholesPricer pu(&put, spot + h, RATE, SIGMA), pd(&put, spot - h, RATE, SIGMA);
        double nc = (cu() - cd()) / (2.0 * h), np = (pu() - pd()) / (2.0 * h);
        worst = std::max(worst, std::max(std::fabs(nc - c.delta()), std::fabs(np - p.delta())));
        if (!(c.delta() > 0.0 && c.delta() < 1.0 && p.delta() > -1.0 && p.delta() < 0.0)) { inRange = false; }
        std::cout << std::setw(7) << std::setprecision(0) << spot << std::setprecision(6) << std::setw(13) << c.delta() << std::setw(13) << nc << std::setw(13) << p.delta() << std::setw(13) << np << "\n";
    }
    verdict(worst < 1e-5, "Delta analytique = derivee numerique, ecart max = " + sci(worst));
    verdict(inRange, "Delta du call dans ]0,1[ et delta du put dans ]-1,0[");
}

void martingale()
{
    title("4. ABSENCE D'ARBITRAGE DANS L'ARBRE : prix actualises = martingale");
    std::cout << "Payoff h(z) = z      -> prix attendu : S0 = 100  (le sous-jacent actualise est une martingale)\n"
                 "Payoff h(z) = 1      -> prix attendu : (1+R)^(-N) = e^(-rT)  (zero-coupon)\n\n";
    std::cout << std::fixed << std::setprecision(8);
    std::cout << std::setw(7) << "N" << std::setw(16) << "Prix h(z)=z" << std::setw(16) << "Prix h(z)=1" << std::setw(16) << "e^(-rT)" << "\n" << std::string(55, '-') << "\n";
    IdentityOption identity(T); ConstantOption constant(T);
    bool ok = true;
    int depths[4] = { 1, 10, 100, 1000 };
    for (int k = 0; k < 4; ++k) {
        CRRPricer a(&identity, depths[k], S0, RATE, SIGMA), b(&constant, depths[k], S0, RATE, SIGMA);
        if (std::fabs(a() - S0) > 1e-7 || std::fabs(b() - std::exp(-RATE * T)) > 1e-10) { ok = false; }
        std::cout << std::setw(7) << depths[k] << std::setw(16) << a() << std::setw(16) << b() << std::setw(16) << std::exp(-RATE * T) << "\n";
    }
    verdict(ok, "Les prix valent S0 et e^(-rT) a toutes les profondeurs : le modele est sans arbitrage");
}

void digitals()
{
    title("5. OPTIONS DIGITALES");
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "(a) Digital call + digital put = e^(-rT) = " << std::exp(-RATE * T) << "\n";
    bool sumOk = true;
    for (double strike = 80.0; strike <= 120.0; strike += 20.0) {
        EuropeanDigitalCallOption dc(T, strike); EuropeanDigitalPutOption dp(T, strike);
        BlackScholesPricer c(&dc, S0, RATE, SIGMA), p(&dp, S0, RATE, SIGMA);
        if (std::fabs(c() + p() - std::exp(-RATE * T)) > 1e-12) { sumOk = false; }
        std::cout << "    K = " << std::setprecision(0) << strike << std::setprecision(6) << " : " << c() << " + " << p() << " = " << c() + p() << "\n";
    }
    verdict(sumOk, "Digital call + digital put = e^(-rT) pour tous les strikes");

    std::cout << "\n(b) Un digital call est l'oppose de la derivee du call par rapport au strike : digital = -dC/dK\n";
    double h = 0.01, worst = 0.0;
    std::cout << std::setw(7) << "K" << std::setw(14) << "Digital call" << std::setw(14) << "-dC/dK" << "\n";
    for (double strike = 80.0; strike <= 120.0; strike += 10.0) {
        CallOption up(T, strike + h), down(T, strike - h);
        EuropeanDigitalCallOption dc(T, strike);
        BlackScholesPricer cu(&up, S0, RATE, SIGMA), cd(&down, S0, RATE, SIGMA), d(&dc, S0, RATE, SIGMA);
        double numeric = -(cu() - cd()) / (2.0 * h);
        worst = std::max(worst, std::fabs(numeric - d()));
        std::cout << std::setw(7) << std::setprecision(0) << strike << std::setprecision(6) << std::setw(14) << d() << std::setw(14) << numeric << "\n";
    }
    verdict(worst < 1e-5, "Digital call = -dC/dK (le digital est la limite d'un spread de calls), ecart max = " + sci(worst));

    std::cout << "\n(c) Dans l'arbre (N=10, U=+10%, D=-10%, R=+5%) : digital call + digital put = (1+R)^(-N)\n";
    EuropeanDigitalCallOption dc(T, 100.0); EuropeanDigitalPutOption dp(T, 100.0);
    CRRPricer c(&dc, 10, S0, 0.10, -0.10, 0.05), p(&dp, 10, S0, 0.10, -0.10, 0.05);
    std::cout << "    " << c() << " + " << p() << " = " << c() + p() << "   (1.05)^(-10) = " << 1.0 / std::pow(1.05, 10) << "\n";
    verdict(std::fabs(c() + p() - 1.0 / std::pow(1.05, 10)) < 1e-12, "Relation exacte dans l'arbre");
}

void american()
{
    title("6. OPTIONS AMERICAINES");
    std::cout << std::fixed << std::setprecision(5);
    const int n = 500;

    std::cout << "(a) Americaine >= europeenne >= valeur intrinseque  (N=" << n << ")\n";
    std::cout << std::setw(7) << "K" << std::setw(12) << "Intrinsq." << std::setw(12) << "Put europ." << std::setw(12) << "Put amer." << std::setw(12) << "Call europ." << std::setw(12) << "Call amer." << "\n"
              << std::string(67, '-') << "\n";
    bool ordering = true, callEqual = true;
    for (double strike = 80.0; strike <= 120.0; strike += 10.0) {
        PutOption pe(T, strike); AmericanPutOption pa(T, strike); CallOption ce(T, strike); AmericanCallOption ca(T, strike);
        CRRPricer a(&pe, n, S0, RATE, SIGMA), b(&pa, n, S0, RATE, SIGMA), c(&ce, n, S0, RATE, SIGMA), d(&ca, n, S0, RATE, SIGMA);
        double intrinsic = std::max(strike - S0, 0.0);
        if (!(b() >= a() - 1e-12 && a() >= 0.0 && b() >= intrinsic - 1e-12)) { ordering = false; }
        if (std::fabs(c() - d()) > 1e-10) { callEqual = false; }
        std::cout << std::setw(7) << std::setprecision(0) << strike << std::setprecision(5) << std::setw(12) << intrinsic << std::setw(12) << a() << std::setw(12) << b() << std::setw(12) << c() << std::setw(12) << d() << "\n";
    }
    verdict(ordering, "Put americain >= put europeen et >= valeur intrinseque");
    verdict(callEqual, "Call americain = call europeen (sans dividende, jamais d'exercice anticipe)");

    std::cout << "\n(b) Prime d'exercice anticipe du put (K=100) selon le taux r  (N=" << n << ")\n";
    std::cout << std::setw(8) << "r" << std::setw(14) << "Put europ." << std::setw(14) << "Put amer." << std::setw(12) << "Prime" << "\n" << std::string(48, '-') << "\n";
    PutOption pe(T, 100.0); AmericanPutOption pa(T, 100.0);
    double rates[6] = { 0.0, 0.01, 0.02, 0.05, 0.08, 0.10 };
    std::vector<double> premiums;
    for (int k = 0; k < 6; ++k) {
        CRRPricer e(&pe, n, S0, rates[k], SIGMA), a(&pa, n, S0, rates[k], SIGMA);
        premiums.push_back(a() - e());
        std::cout << std::setw(8) << std::setprecision(2) << rates[k] << std::setprecision(5) << std::setw(14) << e() << std::setw(14) << a() << std::setw(12) << a() - e() << "\n";
    }
    verdict(std::fabs(premiums[0]) < 1e-9, "r = 0 : la prime est nulle, exercer tot est inutile");
    std::vector<double> positive(premiums.begin() + 1, premiums.end());
    verdict(trend(positive) == 1 && positive[0] > 0.0, "r > 0 : la prime est positive et croit avec le taux (exercer tot permet de placer K)");

    std::cout << "\n(c) Zone d'exercice du put (arbre N=30, U=+3%, D=-2%, R=+1%) : X = exercer, . = garder, - = hors de la monnaie (rien a exercer), de S bas (gauche) a S haut (droite)\n";
    AmericanPutOption zonePut(T, 100.0);
    CRRPricer zone(&zonePut, 30, S0, 0.03, -0.02, 0.01);
    bool monotone = true;
    int steps[6] = { 5, 10, 15, 20, 25, 29 };
    for (int k = 0; k < 6; ++k) {
        int level = steps[k];
        std::string line;
        for (int i = 0; i <= level; ++i) {
            double price = S0 * std::pow(1.03, i) * std::pow(0.98, level - i);
            if (price >= 100.0) { line += "-"; } else if (zone.getExercise(level, i)) { line += "X"; } else { line += "."; }
            if (i > 0 && price < 100.0 && zone.getExercise(level, i) && !zone.getExercise(level, i - 1)) { monotone = false; }
        }
        std::cout << "    n = " << std::setw(2) << level << " : " << line << "\n";
    }
    verdict(monotone, "Exercice uniquement sous un seuil de prix : la zone XXXX.... est d'un seul tenant");
}

void sensitivities()
{
    title("7. SENSIBILITES : sens de variation du prix quand un parametre augmente");
    std::cout << std::fixed << std::setprecision(4);
    std::cout << std::left << std::setw(22) << "Parametre (5 valeurs)" << std::setw(13) << "Option" << std::setw(15) << "Observe" << std::setw(15) << "Attendu" << "Prix successifs\n" << std::string(100, '-') << "\n";

    struct Case { std::string param; int callExpected; int putExpected; };
    // Variation de sigma, S, r, K, T avec les autres parametres fixes
    double sigmas[5] = { 0.10, 0.20, 0.30, 0.40, 0.50 }, spots[5] = { 80.0, 90.0, 100.0, 110.0, 120.0 };
    double rates[5] = { 0.00, 0.02, 0.04, 0.06, 0.08 }, strikes[5] = { 80.0, 90.0, 100.0, 110.0, 120.0 }, maturities[5] = { 0.25, 0.5, 1.0, 2.0, 3.0 };
    Case cases[5] = { { "sigma 10%..50%", 1, 1 }, { "spot 80..120", 1, -1 }, { "taux 0%..8%", 1, -1 }, { "strike 80..120", -1, 1 }, { "maturite 0.25..3", 1, 1 } };
    for (int c = 0; c < 5; ++c) {
        std::vector<double> calls, puts;
        for (int k = 0; k < 5; ++k) {
            double sigma = SIGMA, spot = S0, rate = RATE, strike = 100.0, maturity = T;
            if (c == 0) { sigma = sigmas[k]; }
            if (c == 1) { spot = spots[k]; }
            if (c == 2) { rate = rates[k]; }
            if (c == 3) { strike = strikes[k]; }
            if (c == 4) { maturity = maturities[k]; }
            CallOption call(maturity, strike); PutOption put(maturity, strike);
            calls.push_back(BlackScholesPricer(&call, spot, rate, sigma)());
            puts.push_back(BlackScholesPricer(&put, spot, rate, sigma)());
        }
        std::cout << std::left << std::setw(22) << cases[c].param << std::setw(13) << "Call" << std::setw(15) << trendName(trend(calls)) << std::setw(15) << trendName(cases[c].callExpected);
        for (std::size_t k = 0; k < calls.size(); ++k) { std::cout << std::right << std::setw(9) << calls[k]; }
        std::cout << "\n" << std::left << std::setw(22) << "" << std::setw(13) << "Put" << std::setw(15) << trendName(trend(puts)) << std::setw(15) << trendName(cases[c].putExpected);
        for (std::size_t k = 0; k < puts.size(); ++k) { std::cout << std::right << std::setw(9) << puts[k]; }
        std::cout << "\n";
        verdict(trend(calls) == cases[c].callExpected && trend(puts) == cases[c].putExpected, "Sens de variation conforme pour " + cases[c].param);
    }

    std::cout << "\nPut americain (CRR N=300) : doit croitre avec le strike et la maturite, decroitre avec le spot\n";
    std::vector<double> byStrike, byMaturity, bySpot;
    for (int k = 0; k < 5; ++k) {
        AmericanPutOption a(T, strikes[k]), b(maturities[k], 100.0), c(T, 100.0);
        byStrike.push_back(CRRPricer(&a, 300, S0, RATE, SIGMA)());
        byMaturity.push_back(CRRPricer(&b, 300, S0, RATE, SIGMA)());
        bySpot.push_back(CRRPricer(&c, 300, spots[k], RATE, SIGMA)());
    }
    verdict(trend(byStrike) == 1, "Put americain croissant en strike");
    verdict(trend(byMaturity) == 1, "Put americain croissant en maturite (plus de droits d'exercice)");
    verdict(trend(bySpot) == -1, "Put americain decroissant en sous-jacent");
}


void monteCarloCoherence()
{
    title("8. COHERENCE MONTE-CARLO : PRIX ANALYTIQUE DANS L'INTERVALLE DE CONFIANCE");
    const int paths = 250000;
    CallOption call(T, 100.0);
    PutOption put(T, 100.0);
    BlackScholesPricer bsCall(&call, S0, RATE, SIGMA), bsPut(&put, S0, RATE, SIGMA);
    BlackScholesMCPricer mcCall(&call, S0, RATE, SIGMA), mcPut(&put, S0, RATE, SIGMA);
    mcCall.generate(paths);
    mcPut.generate(paths);
    const std::vector<double> ciCall = mcCall.confidenceInterval();
    const std::vector<double> ciPut = mcPut.confidenceInterval();
    std::cout << std::fixed << std::setprecision(6)
              << "Call : MC = " << mcCall() << " ; IC95% = [" << ciCall[0] << ", " << ciCall[1]
              << "] ; Black-Scholes = " << bsCall() << "\n"
              << "Put  : MC = " << mcPut() << " ; IC95% = [" << ciPut[0] << ", " << ciPut[1]
              << "] ; Black-Scholes = " << bsPut() << "\n";
    verdict(ciCall[0] <= bsCall() && bsCall() <= ciCall[1],
            "Call : le prix Black-Scholes appartient a l'IC Monte-Carlo a 95% (" + std::to_string(paths) + " trajectoires)");
    verdict(ciPut[0] <= bsPut() && bsPut() <= ciPut[1],
            "Put : le prix Black-Scholes appartient a l'IC Monte-Carlo a 95% (" + std::to_string(paths) + " trajectoires)");

    const std::vector<double> dates = {T / 4.0, T / 2.0, 3.0 * T / 4.0, T};
    AsianCallOption asian(dates, 100.0);
    BlackScholesMCPricer mcAsian(&asian, S0, RATE, SIGMA);
    mcAsian.generate(paths);
    const std::vector<double> ciAsian = mcAsian.confidenceInterval();
    std::cout << "Call asiatique (4 fixings) : MC = " << mcAsian() << " ; IC95% = ["
              << ciAsian[0] << ", " << ciAsian[1] << "]\n";
    verdict(mcAsian() >= 0.0 && mcAsian() < bsCall(),
            "Call asiatique : prix positif et inferieur au call europeen correspondant");
}

} // namespace

void runCoherenceDemo()
{
    std::ios::fmtflags savedFlags = std::cout.flags();   // le format du flux est restaure a la fin
    std::streamsize savedPrecision = std::cout.precision();
    nbChecks = 0;
    nbOk = 0;
    parity();
    bounds();
    delta();
    martingale();
    digitals();
    american();
    sensitivities();
    monteCarloCoherence();
    std::cout << "\n" << std::string(78, '=') << "\n BILAN DE LA COHERENCE FINANCIERE : " << nbOk << " / " << nbChecks << " verifications OK\n" << std::string(78, '=') << "\n";
    std::cout.flags(savedFlags);
    std::cout.precision(savedPrecision);
}
