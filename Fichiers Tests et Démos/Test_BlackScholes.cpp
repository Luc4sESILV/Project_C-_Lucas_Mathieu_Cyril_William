#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>

#include "BlackScholesPricer.h"
#include "BlackScholesMCPricer.h"
#include "AsianCallOption.h"
#include "AsianPutOption.h"
#include "CallOption.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"
#include "PutOption.h"
#include "TestUtils.h"
#include "Tests.h"

namespace {

// Valeurs de reference calculees independamment (script Python, formules de Black-Scholes).
struct Reference {
    double S, K, r, sigma, T;
    double call, put, deltaCall, deltaPut, digitalCall, digitalPut, digitalDeltaCall;
};

const int NB_REF = 4;
const Reference REF[NB_REF] = {
    { 42.0, 40.0, 0.10, 0.20, 0.50, 4.759422, 0.808599, 0.779131, -0.220869, 0.699102, 0.252127, 0.052461 },   // exemple de Hull
    { 100.0, 100.0, 0.05, 0.20, 1.00, 10.450584, 5.573526, 0.636831, -0.363169, 0.532325, 0.418905, 0.018762 },
    { 100.0, 120.0, 0.02, 0.30, 2.00, 11.427919, 26.722651, 0.450926, -0.549074, 0.280539, 0.680251, 0.007777 },
    { 80.0, 100.0, 0.03, 0.25, 0.25, 0.191260, 19.444065, 0.048191, -0.951809, 0.036641, 0.955888, 0.008012 }
};

const double TOL = 2e-6;   // les references sont arrondies a 6 decimales

} // namespace

void runBlackScholesTests()
{
    testSection("Black-Scholes : valeurs de reference");

    for (int k = 0; k < NB_REF; ++k) {
        const Reference& ref = REF[k];
        std::string tag = " (jeu " + std::to_string(k + 1) + ")";
        CallOption call(ref.T, ref.K);
        PutOption put(ref.T, ref.K);
        EuropeanDigitalCallOption digitalCall(ref.T, ref.K);
        EuropeanDigitalPutOption digitalPut(ref.T, ref.K);
        BlackScholesPricer pCall(&call, ref.S, ref.r, ref.sigma);
        BlackScholesPricer pPut(&put, ref.S, ref.r, ref.sigma);
        BlackScholesPricer pDigitalCall(&digitalCall, ref.S, ref.r, ref.sigma);
        BlackScholesPricer pDigitalPut(&digitalPut, ref.S, ref.r, ref.sigma);

        checkClose(pCall(), ref.call, TOL, "Prix du call" + tag);
        checkClose(pPut(), ref.put, TOL, "Prix du put" + tag);
        checkClose(pCall.delta(), ref.deltaCall, TOL, "Delta du call" + tag);
        checkClose(pPut.delta(), ref.deltaPut, TOL, "Delta du put" + tag);
        checkClose(pDigitalCall(), ref.digitalCall, TOL, "Prix du digital call" + tag);
        checkClose(pDigitalPut(), ref.digitalPut, TOL, "Prix du digital put" + tag);
        checkClose(pDigitalCall.delta(), ref.digitalDeltaCall, TOL, "Delta du digital call" + tag);
        checkClose(pDigitalPut.delta(), -ref.digitalDeltaCall, TOL, "Delta du digital put" + tag);
    }

    testSection("Black-Scholes : relations d'absence d'arbitrage");

    for (int k = 0; k < NB_REF; ++k) {
        const Reference& ref = REF[k];
        std::string tag = " (jeu " + std::to_string(k + 1) + ")";
        CallOption call(ref.T, ref.K);
        PutOption put(ref.T, ref.K);
        EuropeanDigitalCallOption digitalCall(ref.T, ref.K);
        EuropeanDigitalPutOption digitalPut(ref.T, ref.K);
        BlackScholesPricer pCall(&call, ref.S, ref.r, ref.sigma);
        BlackScholesPricer pPut(&put, ref.S, ref.r, ref.sigma);
        BlackScholesPricer pDc(&digitalCall, ref.S, ref.r, ref.sigma);
        BlackScholesPricer pDp(&digitalPut, ref.S, ref.r, ref.sigma);
        double discounted = ref.K * std::exp(-ref.r * ref.T);

        checkClose(pCall() - pPut(), ref.S - discounted, 1e-10, "Parite call-put" + tag);
        checkClose(pCall.delta() - pPut.delta(), 1.0, 1e-12, "Delta call - delta put = 1" + tag);
        checkClose(pDc() + pDp(), std::exp(-ref.r * ref.T), 1e-12, "Digital call + digital put = e^{-rT}" + tag);
        checkClose(pDc.delta() + pDp.delta(), 0.0, 1e-12, "Deltas digitaux opposes" + tag);
        check(pCall() >= std::max(ref.S - discounted, 0.0) - 1e-12 && pCall() <= ref.S, "Bornes du call" + tag);
        check(pPut() >= std::max(discounted - ref.S, 0.0) - 1e-12 && pPut() <= discounted, "Bornes du put" + tag);
        check(pCall.delta() > 0.0 && pCall.delta() < 1.0, "Delta du call dans ]0,1[" + tag);
        check(pPut.delta() > -1.0 && pPut.delta() < 0.0, "Delta du put dans ]-1,0[" + tag);

        // Delta = derivee du prix par rapport au sous-jacent (difference finie centree)
        double h = 0.01;
        BlackScholesPricer cUp(&call, ref.S + h, ref.r, ref.sigma), cDown(&call, ref.S - h, ref.r, ref.sigma);
        BlackScholesPricer pUp(&put, ref.S + h, ref.r, ref.sigma), pDown(&put, ref.S - h, ref.r, ref.sigma);
        BlackScholesPricer dUp(&digitalCall, ref.S + h, ref.r, ref.sigma), dDown(&digitalCall, ref.S - h, ref.r, ref.sigma);
        checkClose((cUp() - cDown()) / (2.0 * h), pCall.delta(), 1e-5, "Delta call = derivee numerique" + tag);
        checkClose((pUp() - pDown()) / (2.0 * h), pPut.delta(), 1e-5, "Delta put = derivee numerique" + tag);
        checkClose((dUp() - dDown()) / (2.0 * h), pDc.delta(), 1e-5, "Delta digital = derivee numerique" + tag);
    }

    testSection("Black-Scholes : sensibilites et cas limites");

    CallOption call(1.0, 100.0);
    PutOption put(1.0, 100.0);
    BlackScholesPricer base(&call, 100.0, 0.05, 0.2);
    BlackScholesPricer basePut(&put, 100.0, 0.05, 0.2);

    check(BlackScholesPricer(&call, 100.0, 0.05, 0.4)() > base(), "Call croissant en volatilite");
    check(BlackScholesPricer(&put, 100.0, 0.05, 0.4)() > basePut(), "Put croissant en volatilite");
    check(BlackScholesPricer(&call, 110.0, 0.05, 0.2)() > base(), "Call croissant en sous-jacent");
    check(BlackScholesPricer(&put, 110.0, 0.05, 0.2)() < basePut(), "Put decroissant en sous-jacent");
    check(BlackScholesPricer(&call, 100.0, 0.08, 0.2)() > base(), "Call croissant en taux");
    check(BlackScholesPricer(&put, 100.0, 0.08, 0.2)() < basePut(), "Put decroissant en taux");
    CallOption callHighK(1.0, 110.0);
    CallOption callLong(2.0, 100.0);
    check(BlackScholesPricer(&callHighK, 100.0, 0.05, 0.2)() < base(), "Call decroissant en strike");
    check(BlackScholesPricer(&callLong, 100.0, 0.05, 0.2)() > base(), "Call croissant en maturite");

    // Homogeneite de degre 1 : prix(lambda S, lambda K) = lambda * prix(S, K)
    CallOption callScaled(1.0, 300.0);
    checkClose(BlackScholesPricer(&callScaled, 300.0, 0.05, 0.2)(), 3.0 * base(), 1e-9, "Homogeneite : prix(3S, 3K) = 3 prix(S, K)");
    checkClose(BlackScholesPricer(&callScaled, 300.0, 0.05, 0.2).delta(), base.delta(), 1e-12, "Homogeneite : le delta ne depend que de S/K");

    // Cas limites
    CallOption deepItm(1.0, 50.0);
    CallOption deepOtm(0.25, 200.0);
    BlackScholesPricer itm(&deepItm, 200.0, 0.05, 0.2);
    BlackScholesPricer otm(&deepOtm, 50.0, 0.05, 0.2);
    checkClose(itm(), 200.0 - 50.0 * std::exp(-0.05), 1e-6, "Call tres dans la monnaie = S - K e^{-rT}");
    checkClose(itm.delta(), 1.0, 1e-6, "Call tres dans la monnaie : delta = 1");
    checkClose(otm(), 0.0, 1e-10, "Call tres hors de la monnaie : prix = 0");
    checkClose(otm.delta(), 0.0, 1e-10, "Call tres hors de la monnaie : delta = 0");

    // Le pricer est constant : deux appels donnent le meme resultat
    check(base() == base(), "operator() est deterministe");
    const BlackScholesPricer constPricer(&call, 100.0, 0.05, 0.2);
    checkClose(constPricer(), base(), 1e-15, "operator() utilisable sur un pricer const");

    testSection("Black-Scholes : validation des parametres");

    CallOption expiryZero(0.0, 100.0);
    EuropeanDigitalCallOption digital(1.0, 100.0);
    CHECK_THROWS(BlackScholesPricer bad(&call, 0.0, 0.05, 0.2), std::invalid_argument, "Sous-jacent nul refuse");
    CHECK_THROWS(BlackScholesPricer bad(&call, -5.0, 0.05, 0.2), std::invalid_argument, "Sous-jacent negatif refuse");
    CHECK_THROWS(BlackScholesPricer bad(&call, 100.0, 0.05, 0.0), std::invalid_argument, "Volatilite nulle refusee");
    CHECK_THROWS(BlackScholesPricer bad(&call, 100.0, 0.05, -0.2), std::invalid_argument, "Volatilite negative refusee");
    CHECK_THROWS(BlackScholesPricer bad(&expiryZero, 100.0, 0.05, 0.2), std::invalid_argument, "Echeance nulle refusee");
    CHECK_THROWS(BlackScholesPricer bad(static_cast<EuropeanVanillaOption*>(nullptr), 100.0, 0.05, 0.2), std::invalid_argument, "Option vanille nulle refusee");
    CHECK_THROWS(BlackScholesPricer bad(static_cast<EuropeanDigitalOption*>(nullptr), 100.0, 0.05, 0.2), std::invalid_argument, "Option digitale nulle refusee");
    CHECK_THROWS(BlackScholesPricer bad(&digital, 100.0, 0.05, 0.0), std::invalid_argument, "Option digitale : volatilite nulle refusee");
    CHECK_NO_THROW(BlackScholesPricer ok(&call, 100.0, -0.01, 0.2), "Taux d'interet negatif accepte");


    // --- Monte-Carlo : actualisation, cumul des simulations, validation et convergence ---
    testSection("Monte-Carlo : estimation, actualisation et validation");
    class ConstantPayoffOptionMC : public Option {
    public:
        explicit ConstantPayoffOptionMC(double expiry) : Option(expiry) {}
        double payoff(double) const override { return 2.0; }
    };
    class AmericanDummyMC : public Option {
    public:
        explicit AmericanDummyMC(double expiry) : Option(expiry) {}
        double payoff(double z) const override { return z; }
        bool isAmericanOption() const override { return true; }
    };
    ConstantPayoffOptionMC constant(2.0);
    BlackScholesMCPricer deterministic(&constant, 100.0, 0.03, 0.20);
    CHECK_THROWS(deterministic(), std::logic_error, "Prix MC indisponible avant generation");
    CHECK_THROWS(deterministic.confidenceInterval(), std::logic_error, "IC MC indisponible avant generation");
    deterministic.generate(1000);
    check(deterministic.getNbPaths() == 1000, "Le nombre de trajectoires est comptabilise");
    checkClose(deterministic(), 2.0 * std::exp(-0.03 * 2.0), 1e-12,
               "Payoff constant : prix egal au payoff actualise");
    const std::vector<double> deterministicCI = deterministic.confidenceInterval();
    check(std::fabs(deterministicCI[1] - deterministicCI[0]) < 1e-6,
          "Payoff constant : intervalle de confiance quasi nul");
    deterministic.generate(500);
    check(deterministic.getNbPaths() == 1500, "Les generations successives sont cumulees");
    checkClose(deterministic(), 2.0 * std::exp(-0.03 * 2.0), 1e-12,
               "L'estimation reste exacte apres generation incrementale");

    CallOption mcCallOption(1.0, 100.0);
    CHECK_THROWS(BlackScholesMCPricer bad(nullptr, 100.0, 0.05, 0.2), std::invalid_argument,
                 "Option nulle refusee par le pricer MC");
    CHECK_THROWS(BlackScholesMCPricer bad(&mcCallOption, 0.0, 0.05, 0.2), std::invalid_argument,
                 "Sous-jacent nul refuse par le pricer MC");
    CHECK_THROWS(BlackScholesMCPricer bad(&mcCallOption, 100.0, 0.05, 0.0), std::invalid_argument,
                 "Volatilite nulle refusee par le pricer MC");
    CHECK_THROWS(BlackScholesMCPricer bad(&mcCallOption, 100.0, 0.05, -0.2), std::invalid_argument,
                 "Volatilite negative refusee par le pricer MC");
    CallOption zeroExpiryMC(0.0, 100.0);
    CHECK_THROWS(BlackScholesMCPricer bad(&zeroExpiryMC, 100.0, 0.05, 0.2), std::invalid_argument,
                 "Echeance nulle refusee par le pricer MC");
    AmericanDummyMC americanDummy(1.0);
    CHECK_THROWS(BlackScholesMCPricer bad(&americanDummy, 100.0, 0.05, 0.2), std::invalid_argument,
                 "Option americaine refusee par le pricer MC");
    BlackScholesMCPricer validMC(&mcCallOption, 100.0, 0.05, 0.2);
    CHECK_THROWS(validMC.generate(-1), std::invalid_argument, "Nombre de trajectoires negatif refuse");
    CHECK_NO_THROW(validMC.generate(0), "Zero trajectoire supplementaire accepte");

    testSection("Monte-Carlo : options europeennes et asiatiques");
    BlackScholesMCPricer mcCall(&mcCallOption, 100.0, 0.05, 0.2);
    mcCall.generate(150000);
    const std::vector<double> mcCI = mcCall.confidenceInterval();
    BlackScholesPricer analyticCall(&mcCallOption, 100.0, 0.05, 0.2);
    check(mcCI[0] <= analyticCall() && analyticCall() <= mcCI[1],
          "Le prix Black-Scholes est dans l'IC 95% du call MC (150 000 trajectoires)");
    check(mcCall() > 0.0, "Le prix MC du call est positif");

    const std::vector<double> asianDates = {0.25, 0.5, 0.75, 1.0};
    AsianCallOption mcAsianCallOption(asianDates, 100.0);
    AsianPutOption mcAsianPutOption(asianDates, 100.0);
    BlackScholesMCPricer mcAsianCall(&mcAsianCallOption, 100.0, 0.05, 0.2);
    BlackScholesMCPricer mcAsianPut(&mcAsianPutOption, 100.0, 0.05, 0.2);
    mcAsianCall.generate(50000);
    mcAsianPut.generate(50000);
    check(mcAsianCall() >= 0.0 && mcAsianPut() >= 0.0, "Les prix MC asiatiques sont positifs ou nuls");
    check(mcAsianCall() < analyticCall(), "Le call asiatique vaut moins que le call europeen correspondant (meme strike)");
    check(mcAsianPut() < 100.0 * std::exp(-0.05), "Le put asiatique reste sous la borne actualisee du strike");

}
