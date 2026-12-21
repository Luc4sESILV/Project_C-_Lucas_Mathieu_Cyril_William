#include <stdexcept>
#include <string>

#include "AmericanCallOption.h"
#include "AmericanPutOption.h"
#include "AsianCallOption.h"
#include "AsianPutOption.h"
#include "CallOption.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"
#include "PutOption.h"
#include "TestUtils.h"
#include "Tests.h"

namespace {

// Verifie le payoff en 3 points (80, 100, 120) pour une option de strike 100.
void checkPayoffs(const Option& option, double at80, double at100, double at120, const std::string& name)
{
    checkClose(option.payoff(80.0), at80, 1e-12, name + " : payoff(80)");
    checkClose(option.payoff(100.0), at100, 1e-12, name + " : payoff(100)");
    checkClose(option.payoff(120.0), at120, 1e-12, name + " : payoff(120)");
}

} // namespace

void runOptionTests()
{
    testSection("Options : payoffs, types, validation");

    // --- Payoffs (strike 100) ---
    CallOption call(1.0, 100.0);
    PutOption put(1.0, 100.0);
    EuropeanDigitalCallOption digitalCall(1.0, 100.0);
    EuropeanDigitalPutOption digitalPut(1.0, 100.0);
    AmericanCallOption americanCall(1.0, 100.0);
    AmericanPutOption americanPut(1.0, 100.0);

    checkPayoffs(call, 0.0, 0.0, 20.0, "Call");
    checkPayoffs(put, 20.0, 0.0, 0.0, "Put");
    checkPayoffs(digitalCall, 0.0, 1.0, 1.0, "Digital call (1 si z >= K)");
    checkPayoffs(digitalPut, 1.0, 1.0, 0.0, "Digital put (1 si z <= K)");
    checkPayoffs(americanCall, 0.0, 0.0, 20.0, "Call americain");
    checkPayoffs(americanPut, 20.0, 0.0, 0.0, "Put americain");

    checkClose(call.payoff(100.5), 0.5, 1e-12, "Call : payoff juste au-dessus du strike");
    checkClose(put.payoff(99.5), 0.5, 1e-12, "Put : payoff juste en dessous du strike");
    checkClose(call.payoff(0.0), 0.0, 1e-12, "Call : payoff(0) = 0");
    checkClose(put.payoff(0.0), 100.0, 1e-12, "Put : payoff(0) = K");

    // --- Echeance ---
    CallOption longCall(2.5, 100.0);
    checkClose(longCall.getExpiry(), 2.5, 1e-15, "getExpiry() Call");
    checkClose(digitalPut.getExpiry(), 1.0, 1e-15, "getExpiry() Digital put");
    AmericanPutOption longAmerican(0.75, 90.0);
    checkClose(longAmerican.getExpiry(), 0.75, 1e-15, "getExpiry() Put americain");

    // --- Type d'option (enum) ---
    check(call.GetOptionType() == EuropeanVanillaOption::optionType::call, "Call : GetOptionType() = call");
    check(put.GetOptionType() == EuropeanVanillaOption::optionType::put, "Put : GetOptionType() = put");
    check(call.GetOptionType() == optionType::call, "Call : enum accessible aussi via optionType::call");
    check(digitalCall.GetOptionType() == EuropeanDigitalOption::optionType::call, "Digital call : GetOptionType() = call");
    check(digitalPut.GetOptionType() == EuropeanDigitalOption::optionType::put, "Digital put : GetOptionType() = put");

    // --- isAmericanOption() via un pointeur de base (polymorphisme) ---
    const Option* basePointers[6] = { &call, &put, &digitalCall, &digitalPut, &americanCall, &americanPut };
    bool expectedAmerican[6] = { false, false, false, false, true, true };
    for (int k = 0; k < 6; ++k) {
        check(basePointers[k]->isAmericanOption() == expectedAmerican[k],
              "isAmericanOption() via Option* (option " + std::to_string(k) + ")");
    }

    // Le payoff est bien appele de maniere virtuelle depuis un Option*.
    Option* viaBase = new CallOption(1.0, 50.0);
    checkClose(viaBase->payoff(80.0), 30.0, 1e-12, "Appel virtuel de payoff() via Option*");
    delete viaBase;

    // --- Validation des arguments (negatifs interdits, zero autorise) ---
    CHECK_THROWS(CallOption bad(-1.0, 100.0), std::invalid_argument, "CallOption : echeance negative refusee");
    CHECK_THROWS(CallOption bad(1.0, -100.0), std::invalid_argument, "CallOption : strike negatif refuse");
    CHECK_THROWS(PutOption bad(-1.0, 100.0), std::invalid_argument, "PutOption : echeance negative refusee");
    CHECK_THROWS(PutOption bad(1.0, -100.0), std::invalid_argument, "PutOption : strike negatif refuse");
    CHECK_THROWS(EuropeanDigitalCallOption bad(-1.0, 100.0), std::invalid_argument, "Digital call : echeance negative refusee");
    CHECK_THROWS(EuropeanDigitalCallOption bad(1.0, -100.0), std::invalid_argument, "Digital call : strike negatif refuse");
    CHECK_THROWS(EuropeanDigitalPutOption bad(-1.0, 100.0), std::invalid_argument, "Digital put : echeance negative refusee");
    CHECK_THROWS(EuropeanDigitalPutOption bad(1.0, -100.0), std::invalid_argument, "Digital put : strike negatif refuse");
    CHECK_THROWS(AmericanCallOption bad(-1.0, 100.0), std::invalid_argument, "Call americain : echeance negative refusee");
    CHECK_THROWS(AmericanCallOption bad(1.0, -100.0), std::invalid_argument, "Call americain : strike negatif refuse");
    CHECK_THROWS(AmericanPutOption bad(-1.0, 100.0), std::invalid_argument, "Put americain : echeance negative refusee");
    CHECK_THROWS(AmericanPutOption bad(1.0, -100.0), std::invalid_argument, "Put americain : strike negatif refuse");

    CHECK_NO_THROW(CallOption zero(0.0, 0.0), "CallOption : echeance et strike nuls acceptes");
    CHECK_NO_THROW(AmericanPutOption zero(0.0, 0.0), "Put americain : echeance et strike nuls acceptes");


    // --- Options asiatiques : payoff sur moyenne arithmetique et validation ---
    testSection("Options asiatiques : payoff, dates et trajectoires");
    const std::vector<double> dates = {0.25, 0.5, 0.75, 1.0};
    AsianCallOption asianCall(dates, 100.0);
    AsianPutOption asianPut(dates, 100.0);
    checkClose(asianCall.payoffPath(std::vector<double>{80.0, 100.0, 120.0, 100.0}), 0.0, 1e-12,
               "Call asiatique : moyenne 100, payoff nul");
    checkClose(asianPut.payoffPath(std::vector<double>{100.0, 110.0, 120.0, 130.0}), 0.0, 1e-12,
               "Put asiatique OTM : payoff nul");
    checkClose(asianCall.payoffPath(std::vector<double>{100.0, 110.0, 120.0, 130.0}), 15.0, 1e-12,
               "Call asiatique : moyenne 115, payoff 15");
    checkClose(asianPut.payoffPath(std::vector<double>{90.0, 80.0, 70.0, 60.0}), 25.0, 1e-12,
               "Put asiatique : moyenne 75, payoff 25");
    check(asianCall.isAsianOption() && asianPut.isAsianOption(), "Le type asiatique est identifie");
    checkClose(asianCall.getExpiry(), 1.0, 1e-15, "Echeance = derniere date d'observation");
    check(asianCall.getTimeSteps().size() == dates.size(), "Les dates d'observation sont conservees");
    CHECK_THROWS(AsianCallOption bad(std::vector<double>(), 100.0), std::invalid_argument,
                 "Une liste de dates vide est refusee");
    CHECK_THROWS(AsianCallOption bad(std::vector<double>{0.5, 0.5, 1.0}, 100.0), std::invalid_argument,
                 "Des dates non strictement croissantes sont refusees");
    CHECK_THROWS(AsianPutOption bad(std::vector<double>{0.0, 1.0}, 100.0), std::invalid_argument,
                 "Une date nulle est refusee");
    CHECK_THROWS(AsianCallOption bad(dates, -1.0), std::invalid_argument, "Strike asiatique negatif refuse");
    CHECK_THROWS(asianCall.payoffPath(std::vector<double>{100.0}), std::invalid_argument,
                 "Une trajectoire de mauvaise dimension est refusee");

}
