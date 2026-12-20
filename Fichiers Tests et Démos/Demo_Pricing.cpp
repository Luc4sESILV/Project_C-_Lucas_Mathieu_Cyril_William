// Demo_Pricing.cpp : demonstration des arbres, des prix et de la comparaison des methodes.

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "AmericanCallOption.h"
#include "AmericanPutOption.h"
#include "BinaryTree.h"
#include "BlackScholesPricer.h"
#include "BlackScholesMCPricer.h"
#include "AsianCallOption.h"
#include "AsianPutOption.h"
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
const int N = 1000;

void title(const std::string& text)
{
    std::cout << "\n" << std::string(78, '=') << "\n " << text << "\n" << std::string(78, '=') << "\n";
}

double roundTo(double x, int decimals)
{
    double factor = std::pow(10.0, decimals);
    return std::round(x * factor) / factor;
}

std::string moneyness(bool isCall, double strike)
{
    if (strike == S0) {
        return "ATM";
    }
    if (isCall) {
        if (strike < S0) {
            return "ITM";
        }
        return "OTM";
    }
    if (strike > S0) {
        return "ITM";
    }
    return "OTM";
}

std::string label(const std::string& name, double strike, bool isCall)
{
    std::ostringstream oss;
    oss << name << " K=" << std::fixed << std::setprecision(0) << strike << " (" << moneyness(isCall, strike) << ")";
    return oss.str();
}

// Affiche un arbre avec le format numerique par defaut (sans les reglages fixed/precision de la demo).
template <typename T>
void showTree(const BinaryTree<T>& tree)
{
    std::ios::fmtflags savedFlags = std::cout.flags();
    std::streamsize savedPrecision = std::cout.precision();
    std::cout.unsetf(std::ios::floatfield);
    std::cout.precision(6);
    tree.display();
    std::cout.flags(savedFlags);
    std::cout.precision(savedPrecision);
}

std::string yesNo(bool value)
{
    if (value) {
        return "oui";
    }
    return "non";
}

// Ligne de comparaison Black-Scholes / arbre CRR / formule fermee CRR pour une option europeenne.
template <typename OptionType>
void europeanRow(const std::string& text, OptionType& option)
{
    BlackScholesPricer bs(&option, S0, RATE, SIGMA);
    CRRPricer crr(&option, N, S0, RATE, SIGMA);
    double closedBS = bs();
    double tree = crr();
    double closedCRR = crr(true);
    std::cout << std::left << std::setw(27) << text << std::right << std::fixed << std::setprecision(5)
              << std::setw(11) << closedBS << std::setw(11) << tree << std::setw(11) << closedCRR
              << std::setw(11) << std::fabs(closedBS - tree) << "\n";
}

void americanRow(const std::string& text, Option& american, Option& european)
{
    CRRPricer am(&american, N, S0, RATE, SIGMA);
    CRRPricer eu(&european, N, S0, RATE, SIGMA);
    double a = am();
    double e = eu();
    std::cout << std::left << std::setw(27) << text << std::right << std::fixed << std::setprecision(5)
              << std::setw(11) << e << std::setw(11) << a << std::setw(11) << (a - e)
              << std::setw(14) << yesNo(am.getExercise(0, 0)) << "\n";
}

// ---------------------------------------------------------------------------
void demoTrees()
{
    title("1. AFFICHAGE D'ARBRES  (S0=100, U=+10%, D=-10%, R=+5%, N=4, K=100)");
    const double up = 0.10, down = -0.10, rate = 0.05;
    const int depth = 4;
    std::cout << "q = (R - D) / (U - D) = " << (rate - down) / (up - down) << "\n";

    BinaryTree<double> spot;
    spot.setDepth(depth);
    for (int n = 0; n <= depth; ++n) {
        for (int i = 0; i <= n; ++i) {
            spot.setNode(n, i, roundTo(S0 * std::pow(1.0 + up, i) * std::pow(1.0 + down, n - i), 1));
        }
    }
    std::cout << "\n--- Prix du sous-jacent S(n,i) = S0 (1+U)^i (1+D)^(n-i)   (arrondis a 0.1) ---\n";
    showTree(spot);

    CallOption call(1.0, 100.0);
    CRRPricer callPricer(&call, depth, S0, up, down, rate);
    BinaryTree<double> callTree;
    callTree.setDepth(depth);
    for (int n = 0; n <= depth; ++n) {
        for (int i = 0; i <= n; ++i) {
            callTree.setNode(n, i, roundTo(callPricer.get(n, i), 2));
        }
    }
    std::cout << "\n--- Call europeen K=100 : valeurs H(n,i) (recurrence arriere, arrondies a 0.01) ---\n";
    showTree(callTree);
    std::cout << "Prix = H(0,0) = " << std::fixed << std::setprecision(6) << callPricer()
              << "   formule fermee = " << callPricer(true) << "\n";

    AmericanPutOption americanPut(1.0, 100.0);
    CRRPricer putPricer(&americanPut, depth, S0, up, down, rate);
    BinaryTree<double> putTree;
    BinaryTree<bool> exercise;
    putTree.setDepth(depth);
    exercise.setDepth(depth);
    for (int n = 0; n <= depth; ++n) {
        for (int i = 0; i <= n; ++i) {
            putTree.setNode(n, i, roundTo(putPricer.get(n, i), 2));
            exercise.setNode(n, i, putPricer.getExercise(n, i));
        }
    }
    std::cout << "\n--- Put americain K=100 : valeurs H(n,i) ---\n";
    showTree(putTree);
    std::cout << "\n--- Put americain K=100 : politique d'exercice (1 = on exerce, 0 = on garde) ---\n";
    showTree(exercise);
    std::cout << "Lecture : on exerce sur la branche basse (sous-jacent faible, put dans la monnaie) des que la valeur\n"
                 "intrinseque depasse la continuation. A l'echeance (n=4), l'exercice vaut 1 par convention du sujet.\n"
                 "Attention : les 1 sur la branche haute (ex. noeud (3,3), S=133.1) sont des egalites 0 >= 0 (valeur intrinseque\n"
                 "nulle ET continuation nulle) : la regle du sujet donne 'exercer', sans aucun sens financier.\n"
              << "Prix du put americain = " << std::fixed << std::setprecision(6) << putPricer() << "\n";
}

// ---------------------------------------------------------------------------
void demoEuropeanPrices()
{
    title("2. OPTIONS EUROPEENNES : 3 METHODES  (S=100, r=5%, sigma=20%, T=1, CRR N=1000)");
    std::cout << std::left << std::setw(27) << "Option" << std::right << std::setw(11) << "BS fermee" << std::setw(11) << "CRR arbre"
              << std::setw(11) << "CRR fermee" << std::setw(11) << "|BS-CRR|" << "\n" << std::string(71, '-') << "\n";
    double strikes[3] = { 80.0, 100.0, 120.0 };
    for (int k = 0; k < 3; ++k) { CallOption o(T, strikes[k]); europeanRow(label("Call", strikes[k], true), o); }
    for (int k = 0; k < 3; ++k) { PutOption o(T, strikes[k]); europeanRow(label("Put", strikes[k], false), o); }
    for (int k = 0; k < 3; ++k) { EuropeanDigitalCallOption o(T, strikes[k]); europeanRow(label("Digital call", strikes[k], true), o); }
    for (int k = 0; k < 3; ++k) { EuropeanDigitalPutOption o(T, strikes[k]); europeanRow(label("Digital put", strikes[k], false), o); }
    std::cout << "Les trois methodes concordent a ~1e-3 pres pour les vanilles ; l'ecart des digitales (~1e-2) vient\n"
                 "de la discontinuite du payoff, que l'arbre approche mal.\n";
}

void demoAmericanPrices()
{
    title("3. OPTIONS AMERICAINES vs EUROPEENNES  (memes parametres, CRR N=1000)");
    std::cout << std::left << std::setw(27) << "Option" << std::right << std::setw(11) << "Europeen" << std::setw(11) << "Americain"
              << std::setw(11) << "Prime" << std::setw(14) << "Exercice t=0" << "\n" << std::string(74, '-') << "\n";
    double strikes[3] = { 80.0, 100.0, 120.0 };
    for (int k = 0; k < 3; ++k) {
        AmericanCallOption a(T, strikes[k]); CallOption e(T, strikes[k]);
        americanRow(label("Call", strikes[k], true), a, e);
    }
    for (int k = 0; k < 3; ++k) {
        AmericanPutOption a(T, strikes[k]); PutOption e(T, strikes[k]);
        americanRow(label("Put", strikes[k], false), a, e);
    }
    std::cout << "Call americain = call europeen (pas de dividende : jamais d'interet a exercer avant l'echeance).\n"
                 "Le put americain vaut plus que l'europeen, surtout dans la monnaie : exercer tot permet de placer K au taux r.\n";
}

void demoConvergence()
{
    title("4. CONVERGENCE DE CRR VERS BLACK-SCHOLES (ATM, K=100)");
    CallOption call(T, 100.0);
    PutOption put(T, 100.0);
    EuropeanDigitalCallOption digital(T, 100.0);
    AmericanPutOption american(T, 100.0);
    BlackScholesPricer bsCall(&call, S0, RATE, SIGMA), bsPut(&put, S0, RATE, SIGMA), bsDigital(&digital, S0, RATE, SIGMA);
    std::cout << "References Black-Scholes : call " << std::fixed << std::setprecision(5) << bsCall() << ", put " << bsPut()
              << ", digital call " << bsDigital() << "\n\n";
    std::cout << std::setw(7) << "N" << std::setw(12) << "Call CRR" << std::setw(11) << "|ecart|" << std::setw(12) << "Put CRR" << std::setw(11) << "|ecart|"
              << std::setw(12) << "Digital" << std::setw(11) << "|ecart|" << std::setw(15) << "Put americain" << "\n" << std::string(89, '-') << "\n";
    int depths[7] = { 10, 50, 100, 250, 500, 1000, 2000 };
    for (int k = 0; k < 7; ++k) {
        CRRPricer a(&call, depths[k], S0, RATE, SIGMA), b(&put, depths[k], S0, RATE, SIGMA);
        CRRPricer c(&digital, depths[k], S0, RATE, SIGMA), d(&american, depths[k], S0, RATE, SIGMA);
        std::cout << std::setw(7) << depths[k] << std::setw(12) << a() << std::setw(11) << std::fabs(a() - bsCall())
                  << std::setw(12) << b() << std::setw(11) << std::fabs(b() - bsPut())
                  << std::setw(12) << c() << std::setw(11) << std::fabs(c() - bsDigital()) << std::setw(15) << d() << "\n";
    }
    std::cout << "L'erreur diminue globalement avec N, en oscillant legerement (effet de la position du strike sur la grille).\n";
}

void demoEarlyExercise()
{
    title("5. PUT AMERICAIN : FRONTIERE D'EXERCICE  (K=100, r=5%, sigma=20%, T=1, N=1000)");
    PutOption european(T, 100.0);
    AmericanPutOption american(T, 100.0);
    std::cout << std::setw(8) << "Spot" << std::setw(12) << "Intrinseque" << std::setw(12) << "Put europ." << std::setw(12) << "Put americ."
              << std::setw(12) << "Prime" << std::setw(16) << "Exercer a t=0 ?" << "\n" << std::string(72, '-') << "\n";
    double spots[9] = { 50.0, 60.0, 70.0, 75.0, 80.0, 85.0, 90.0, 100.0, 110.0 };
    for (int k = 0; k < 9; ++k) {
        BlackScholesPricer bs(&european, spots[k], RATE, SIGMA);
        CRRPricer am(&american, N, spots[k], RATE, SIGMA);
        std::cout << std::setw(8) << std::setprecision(1) << spots[k] << std::setprecision(5) << std::setw(12) << std::max(100.0 - spots[k], 0.0)
                  << std::setw(12) << bs() << std::setw(12) << am() << std::setw(12) << am() - bs() << std::setw(16) << yesNo(am.getExercise(0, 0)) << "\n";
    }
    std::cout << "Sous un spot critique (entre 80 et 85 ici), le put americain vaut exactement sa valeur intrinseque :\n"
                 "il est optimal d'exercer immediatement. Au-dessus, on garde l'option (valeur temps positive).\n";
}

void demoDelta()
{
    title("6. DELTA : FORMULE FERMEE vs ARBRE (delta du 1er pas de l'arbre, N=1000)");
    double h = T / N;
    double up = std::exp((RATE + 0.5 * SIGMA * SIGMA) * h + SIGMA * std::sqrt(h)) - 1.0;
    double down = std::exp((RATE + 0.5 * SIGMA * SIGMA) * h - SIGMA * std::sqrt(h)) - 1.0;
    std::cout << "Delta CRR = (H(1,1) - H(1,0)) / (S(1,1) - S(1,0))   avec U=" << std::setprecision(5) << up << ", D=" << down << "\n\n";
    std::cout << std::setw(8) << "Strike" << std::setw(14) << "Call BS" << std::setw(14) << "Call CRR" << std::setw(14) << "Put BS" << std::setw(14) << "Put CRR" << "\n"
              << std::string(64, '-') << "\n";
    double strikes[3] = { 80.0, 100.0, 120.0 };
    for (int k = 0; k < 3; ++k) {
        CallOption call(T, strikes[k]);
        PutOption put(T, strikes[k]);
        BlackScholesPricer bsCall(&call, S0, RATE, SIGMA), bsPut(&put, S0, RATE, SIGMA);
        CRRPricer crrCall(&call, N, S0, RATE, SIGMA), crrPut(&put, N, S0, RATE, SIGMA);
        double span = S0 * (1.0 + up) - S0 * (1.0 + down);
        std::cout << std::setw(8) << std::setprecision(0) << strikes[k] << std::setprecision(5)
                  << std::setw(14) << bsCall.delta() << std::setw(14) << (crrCall.get(1, 1) - crrCall.get(1, 0)) / span
                  << std::setw(14) << bsPut.delta() << std::setw(14) << (crrPut.get(1, 1) - crrPut.get(1, 0)) / span << "\n";
    }
}

void demoErrors()
{
    title("7. PREVENTION DES VALEURS IMPOSSIBLES (exceptions attendues)");
    CallOption call(T, 100.0);
    AmericanPutOption american(T, 100.0);
    CRRPricer tree(&call, 3, S0, 0.10, -0.05, 0.02);
#define SHOW_ERROR(text, statement)                                                                       \
    do {                                                                                                  \
        try { statement; std::cout << "  " << text << " -> AUCUNE EXCEPTION (inattendu)\n"; }              \
        catch (const std::exception& e) { std::cout << "  " << text << "\n      -> " << e.what() << "\n"; } \
    } while (0)
    SHOW_ERROR("Call avec strike negatif", CallOption bad(1.0, -100.0));
    SHOW_ERROR("Arbitrage : R = 20% > U = 10%", CRRPricer bad(&call, 3, S0, 0.10, -0.05, 0.20));
    SHOW_ERROR("Volatilite nulle (Black-Scholes)", BlackScholesPricer bad(&call, S0, RATE, 0.0));
    SHOW_ERROR("Profondeur nulle (constructeur Black-Scholes du CRR)", CRRPricer bad(&call, 0, S0, RATE, SIGMA));
    SHOW_ERROR("Indice hors de l'arbre : get(5, 0) avec N = 3", tree.get(5, 0));
    SHOW_ERROR("Formule fermee demandee pour une option americaine", CRRPricer(&american, 10, S0, RATE, SIGMA)(true));
    SHOW_ERROR("Pointeur d'option nul", CRRPricer bad(nullptr, 3, S0, 0.10, -0.05, 0.02));
#undef SHOW_ERROR
}

void demoCost()
{
    title("8. COUT DE L'ARBRE : TEMPS DE CALCUL DU PUT AMERICAIN SELON N (complexite O(N^2))");
    AmericanPutOption american(T, 100.0);
    std::cout << std::setw(8) << "N" << std::setw(14) << "Noeuds" << std::setw(14) << "Temps (ms)" << std::setw(16) << "Ratio vs prec." << "\n"
              << std::string(54, '-') << "\n";
    int depths[5] = { 250, 500, 1000, 2000, 4000 };
    double previous = 0.0;
    for (int k = 0; k < 5; ++k) {
        std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
        CRRPricer pricer(&american, depths[k], S0, RATE, SIGMA);
        double price = pricer();
        std::chrono::steady_clock::time_point stop = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(stop - start).count();
        std::cout << std::setw(8) << depths[k] << std::setw(14) << static_cast<long long>((depths[k] + 1.0) * (depths[k] + 2.0) / 2.0) << std::setw(14) << std::setprecision(1) << ms;
        if (previous > 0.0) {
            std::cout << std::setw(16) << std::setprecision(2) << ms / previous;
        }
        std::cout << "   (prix " << std::setprecision(5) << price << ")\n";
        previous = ms;
    }
    std::cout << "Quand N double, le temps est multiplie par ~4 : c'est la limite principale de l'arbre complet.\n";
}


void demoMonteCarlo()
{
    title("9. PRICING MONTE-CARLO : OPTIONS EUROPEENNES ET ASIATIQUES");
    const int paths = 200000;
    std::cout << "Parametres : S0=100, K=100, r=5%, sigma=20%, T=1 ; trajectoires = " << paths << "\n";
    std::cout << "Les intervalles affiches sont des intervalles de confiance a 95%.\n\n";
    CallOption call(T, 100.0);
    PutOption put(T, 100.0);
    BlackScholesPricer bsCall(&call, S0, RATE, SIGMA), bsPut(&put, S0, RATE, SIGMA);
    BlackScholesMCPricer mcCall(&call, S0, RATE, SIGMA), mcPut(&put, S0, RATE, SIGMA);
    mcCall.generate(paths);
    mcPut.generate(paths);
    auto display = [](const std::string& name, BlackScholesMCPricer& mc, bool hasBlackScholesReference, double reference) {
        const std::vector<double> ci = mc.confidenceInterval();
        std::cout << std::left << std::setw(29) << name << std::right
                  << std::setw(12) << mc() << "  IC95% [" << ci[0] << ", " << ci[1] << "]";
        if (hasBlackScholesReference) std::cout << "  BS=" << reference;
        std::cout << "\n";
    };
    display("Call europeen", mcCall, true, bsCall());
    display("Put europeen", mcPut, true, bsPut());

    std::vector<double> dates;
    const int observations = 12;
    for (int k = 1; k <= observations; ++k) dates.push_back(T * k / observations);
    AsianCallOption asianCall(dates, 100.0);
    AsianPutOption asianPut(dates, 100.0);
    BlackScholesMCPricer mcAsianCall(&asianCall, S0, RATE, SIGMA);
    BlackScholesMCPricer mcAsianPut(&asianPut, S0, RATE, SIGMA);
    mcAsianCall.generate(paths);
    mcAsianPut.generate(paths);
    display("Call asiatique (12 fixings)", mcAsianCall, false, 0.0);
    display("Put asiatique (12 fixings)", mcAsianPut, false, 0.0);
    std::cout << "\nLecture : le prix europeen est compare a la formule fermee Black-Scholes ; les options asiatiques\n"
                 "sont evaluees sur la moyenne arithmetique des 12 observations.\n";
}

} // namespace

void runPricingDemo()
{
    std::ios::fmtflags savedFlags = std::cout.flags();   // le format du flux est restaure a la fin
    std::streamsize savedPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(5);
    demoTrees();
    demoEuropeanPrices();
    demoAmericanPrices();
    demoConvergence();
    demoEarlyExercise();
    demoDelta();
    demoErrors();
    demoCost();
    demoMonteCarlo();
    std::cout << "\n";
    std::cout.flags(savedFlags);
    std::cout.precision(savedPrecision);
}
