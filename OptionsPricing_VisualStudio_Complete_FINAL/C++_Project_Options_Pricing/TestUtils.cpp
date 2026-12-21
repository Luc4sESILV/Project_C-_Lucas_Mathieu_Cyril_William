#include "TestUtils.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

bool verboseMode = false;
std::string currentTitle = "";
int sectionPassed = 0;
int sectionTotal = 0;
int totalPassed = 0;
int totalTests = 0;

void closeSection()
{
    if (currentTitle.empty()) {
        return;
    }
    std::cout << "== " << currentTitle << " : " << sectionPassed << " / " << sectionTotal << "\n\n";
    currentTitle = "";
}

} // namespace

void testSection(const std::string& title)
{
    closeSection();
    currentTitle = title;
    sectionPassed = 0;
    sectionTotal = 0;
    if (verboseMode) {
        std::cout << "-- " << title << "\n";
    }
}

void check(bool condition, const std::string& name)
{
    ++sectionTotal;
    ++totalTests;
    if (condition) {
        ++sectionPassed;
        ++totalPassed;
        if (verboseMode) {
            std::cout << "  [PASS] " << name << "\n";
        }
    } else {
        std::cout << "  [FAIL] " << name << "\n";
    }
}

void checkClose(double actual, double expected, double tolerance, const std::string& name)
{
    bool ok = std::fabs(actual - expected) <= tolerance;
    check(ok, name);
    if (!ok) {
        std::cout << std::setprecision(10) << "         obtenu " << actual << ", attendu " << expected
                  << " (tolerance " << tolerance << ")\n";
    }
}

void setVerbose(bool verbose)
{
    verboseMode = verbose;
}

void resetTests()
{
    currentTitle = "";
    sectionPassed = 0;
    sectionTotal = 0;
    totalPassed = 0;
    totalTests = 0;
}

int printSummary()
{
    closeSection();
    int failed = totalTests - totalPassed;
    std::cout << "=========================================\n";
    std::cout << " BILAN : " << totalPassed << " / " << totalTests << " tests reussis";
    if (failed > 0) {
        std::cout << "  (" << failed << " ECHEC(S))";
    }
    std::cout << "\n=========================================\n";
    return failed;
}
