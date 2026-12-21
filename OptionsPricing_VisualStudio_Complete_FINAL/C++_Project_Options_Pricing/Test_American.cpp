#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>

#include "AmericanCallOption.h"
#include "AmericanPutOption.h"
#include "CRRPricer.h"
#include "CallOption.h"
#include "EuropeanDigitalCallOption.h"
#include "PutOption.h"
#include "TestUtils.h"
#include "Tests.h"

namespace {

const double S0 = 100.0;

// Prix du sous-jacent au noeud (n, i) pour des parametres U, D donnes.
double stockAt(int n, int i, double up, double down)
{
    return S0 * std::pow(1.0 + up, i) * std::pow(1.0 + down, n - i);
}

} // namespace

void runAmericanTests()
{
    testSection("Americaines : arbre N=2 calcule a la main (U=10%, D=-10%, R=5%)");

    AmericanPutOption amPut(1.0, 100.0);
    AmericanCallOption amCall(1.0, 100.0);
    CRRPricer p(&amPut, 2, S0, 0.10, -0.10, 0.05);
    checkClose(p.get(2, 0), 19.0, 1e-12, "Put americain : H(2,0) = 19");
    checkClose(p.get(2, 1), 1.0, 1e-12, "Put americain : H(2,1) = 1");
    checkClose(p.get(1, 0), 10.0, 1e-12, "Put americain : H(1,0) = 10 (exercice, valeur intrinseque)");
    checkClose(p.get(1, 1), 0.238095, 1e-6, "Put americain : H(1,1) = 0.238095 (continuation)");
    checkClose(p(), 2.551020, 1e-6, "Put americain : prix = 2.551020");
    check(p.getExercise(1, 0), "Put americain : exercice en (1,0) (S = 90)");
    check(!p.getExercise(1, 1), "Put americain : pas d'exercice en (1,1) (S = 110)");
    check(!p.getExercise(0, 0), "Put americain : pas d'exercice en (0,0)");
    check(p.getExercise(2, 0) && p.getExercise(2, 1), "Put americain : a l'echeance, exercice des noeuds dans la monnaie");

    CRRPricer c(&amCall, 2, S0, 0.10, -0.10, 0.05);
    checkClose(c(), 10.714286, 1e-6, "Call americain N=2 : prix = prix europeen = 10.714286");
    check(!c.getExercise(1, 1), "Call americain : pas d'exercice en (1,1) (continuation 15 > intrinseque 10)");
    check(!c.getExercise(0, 0), "Call americain : pas d'exercice en (0,0)");

    CRRPricer p3(&amPut, 3, S0, 0.10, -0.10, 0.05);
    checkClose(p3(), 2.822319, 1e-6, "Put americain N=3 : prix = 2.822319");
    check(p3.getExercise(2, 0) && p3.getExercise(1, 0), "Put americain N=3 : exercice sur la branche basse");

    testSection("Americaines : comparaison avec les europeennes (N=60, U=3%, D=-2%, R=1%)");

    const double up = 0.03, down = -0.02, rate = 0.01;
    const int n = 60;
    CallOption euCallOpt(1.0, 100.0);
    PutOption euPutOpt(1.0, 100.0);
    CRRPricer euCall(&euCallOpt, n, S0, up, down, rate);
    CRRPricer euPut(&euPutOpt, n, S0, up, down, rate);
    CRRPricer amCallP(&amCall, n, S0, up, down, rate);
    CRRPricer amPutP(&amPut, n, S0, up, down, rate);

    check(amPutP() > euPut() + 1e-6, "Put americain > put europeen (R > 0)");
    check(amPutP() <= 100.0, "Put americain <= K");
    checkClose(amCallP(), euCall(), 1e-10, "Call americain = call europeen (pas de dividende)");

    bool callNodesEqual = true, putAbovePayoff = true, putAboveEuropean = true;
    for (int m = 0; m <= n; ++m) {
        for (int i = 0; i <= m; ++i) {
            if (std::fabs(amCallP.get(m, i) - euCall.get(m, i)) > 1e-10) { callNodesEqual = false; }
            double intrinsic = std::max(100.0 - stockAt(m, i, up, down), 0.0);
            if (amPutP.get(m, i) < intrinsic - 1e-12) { putAbovePayoff = false; }
            if (amPutP.get(m, i) < euPut.get(m, i) - 1e-12) { putAboveEuropean = false; }
        }
    }
    check(callNodesEqual, "Call americain = call europeen a chaque noeud");
    check(putAbovePayoff, "Put americain >= valeur intrinseque a chaque noeud");
    check(putAboveEuropean, "Put americain >= put europeen a chaque noeud");

    CRRPricer euPutZero(&euPutOpt, n, S0, up, down, 0.0);
    CRRPricer amPutZero(&amPut, n, S0, up, down, 0.0);
    checkClose(amPutZero(), euPutZero(), 1e-12, "R = 0 : put americain = put europeen");

    testSection("Americaines : politique d'exercice anticipe");

    // Recalcul independant de la regle : exercice <=> valeur intrinseque >= valeur de continuation
    double q = (rate - down) / (up - down);
    bool ruleOk = true, valueIsMax = true, monotone = true;
    for (int m = 0; m < n; ++m) {
        for (int i = 0; i <= m; ++i) {
            double continuation = (q * amPutP.get(m + 1, i + 1) + (1.0 - q) * amPutP.get(m + 1, i)) / (1.0 + rate);
            double intrinsic = std::max(100.0 - stockAt(m, i, up, down), 0.0);
            if (amPutP.getExercise(m, i) != (intrinsic >= continuation)) { ruleOk = false; }
            if (std::fabs(amPutP.get(m, i) - std::max(intrinsic, continuation)) > 1e-12) { valueIsMax = false; }
            // zone d'exercice du put : si on exerce en i, on exerce aussi pour un sous-jacent plus bas (i - 1)
            if (i > 0 && intrinsic > 0.0 && amPutP.getExercise(m, i) && !amPutP.getExercise(m, i - 1)) { monotone = false; }
        }
    }
    check(ruleOk, "getExercise(n,i) = (intrinseque >= continuation) pour tous les noeuds n < N");
    check(valueIsMax, "H(n,i) = max(continuation, intrinseque) pour tous les noeuds n < N");
    check(monotone, "Zone d'exercice du put : sous un seuil de prix (monotone en i)");
    check(amPutP.getExercise(n - 1, 0), "Exercice quand le sous-jacent s'est effondre (noeud (N-1, 0))");
    check(!amPutP.getExercise(0, 0), "Pas d'exercice immediat pour un put at-the-money");

    // Option tres dans la monnaie : exercice immediat, prix = K - S0
    AmericanPutOption deepPut(1.0, 100.0);
    CRRPricer deep(&deepPut, 100, 50.0, 0.05, 0.2);
    check(deep.getExercise(0, 0), "Put tres dans la monnaie : exercice immediat");
    checkClose(deep(), 50.0, 1e-9, "Put tres dans la monnaie : prix = K - S0");

    // Une option europeenne n'a jamais d'exercice anticipe
    bool neverExercised = true;
    for (int m = 0; m < n; ++m) {
        for (int i = 0; i <= m; ++i) {
            if (euPut.getExercise(m, i) || euCall.getExercise(m, i)) { neverExercised = false; }
        }
    }
    check(neverExercised, "Options europeennes : getExercise() toujours faux avant l'echeance");

    testSection("Americaines : modele Black-Scholes (constructeur r, sigma)");

    AmericanPutOption amPut1(1.0, 100.0);
    CRRPricer ref(&amPut1, 2000, S0, 0.05, 0.2);
    checkClose(ref(), 6.0905, 5e-3, "Put americain (S=K=100, r=5%, sigma=20%, T=1) ~ 6.09");
    PutOption euPut1(1.0, 100.0);
    CRRPricer euRef(&euPut1, 2000, S0, 0.05, 0.2);
    checkClose(ref() - euRef(), 0.5169, 5e-3, "Prime d'exercice anticipe ~ 0.517");

    AmericanCallOption amCall1(1.0, 100.0);
    CallOption euCall1(1.0, 100.0);
    CRRPricer amCallRef(&amCall1, 500, S0, 0.05, 0.2);
    CRRPricer euCallRef(&euCall1, 500, S0, 0.05, 0.2);
    checkClose(amCallRef(), euCallRef(), 1e-10, "Call americain = call europeen (constructeur BS)");

    // Sensibilites du put americain
    double previous = 1e9;
    bool decreasingInRate = true;
    double rates[3] = { 0.01, 0.05, 0.10 };
    for (int k = 0; k < 3; ++k) {
        CRRPricer a(&amPut1, 300, S0, rates[k], 0.2);
        if (a() > previous) { decreasingInRate = false; }
        previous = a();
    }
    check(decreasingInRate, "Put americain decroissant en taux d'interet");

    CRRPricer lowRate(&amPut1, 300, S0, 0.02, 0.2), highRate(&amPut1, 300, S0, 0.08, 0.2);
    PutOption euPutR(1.0, 100.0);
    CRRPricer euLow(&euPutR, 300, S0, 0.02, 0.2), euHigh(&euPutR, 300, S0, 0.08, 0.2);
    double premiumLow = lowRate() - euLow(), premiumHigh = highRate() - euHigh();
    check(premiumLow > 0.0 && premiumHigh > premiumLow, "La prime d'exercice anticipe croit avec le taux");

    AmericanPutOption shortPut(0.5, 100.0);
    CRRPricer shortMaturity(&shortPut, 300, S0, 0.05, 0.2), longMaturity(&amPut1, 300, S0, 0.05, 0.2);
    check(longMaturity() > shortMaturity(), "Put americain croissant en maturite");

    AmericanPutOption highStrike(1.0, 110.0);
    CRRPricer hk(&highStrike, 300, S0, 0.05, 0.2), lk(&amPut1, 300, S0, 0.05, 0.2);
    check(hk() > lk(), "Put americain croissant en strike");
    CRRPricer hs(&amPut1, 300, 110.0, 0.05, 0.2), ls(&amPut1, 300, 100.0, 0.05, 0.2);
    check(hs() < ls(), "Put americain decroissant en sous-jacent");

    testSection("Americaines : restrictions d'usage");

    CHECK_THROWS(amPutP(true), std::logic_error, "Formule fermee refusee pour un put americain");
    CHECK_THROWS(amCallP(true), std::logic_error, "Formule fermee refusee pour un call americain");
    CHECK_NO_THROW(euPut(true), "Formule fermee autorisee pour une option europeenne");
    CHECK_THROWS(amPutP.getExercise(n + 1, 0), std::out_of_range, "getExercise : indice invalide");
    CHECK_THROWS(CRRPricer bad(&amPut, 3, S0, 0.10, -0.05, 0.20), std::invalid_argument, "Arbitrage detecte aussi pour les options americaines");
    CHECK_THROWS(CRRPricer bad(&amPut, 0, S0, 0.05, 0.2), std::invalid_argument, "Constructeur BS : profondeur 0 refusee (americaine)");

    EuropeanDigitalCallOption digital(1.0, 100.0);
    CRRPricer digitalPricer(&digital, 10, S0, 0.10, -0.10, 0.05);
    check(!digitalPricer.getExercise(0, 0), "Option digitale europeenne : pas d'exercice anticipe");
}
