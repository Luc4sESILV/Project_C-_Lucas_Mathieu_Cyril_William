#pragma once

#include <string>

// Mini bibliotheque de test (sans dependance externe).

// Demarre une nouvelle section de tests (cloture la precedente et affiche son bilan).
void testSection(const std::string& title);

// Enregistre un test : condition vraie = reussi.
void check(bool condition, const std::string& name);

// Test numerique : |actual - expected| <= tolerance (affiche les deux valeurs en cas d'echec).
void checkClose(double actual, double expected, double tolerance, const std::string& name);

// Affiche aussi les tests reussis (par defaut : seulement les echecs et le bilan par section).
void setVerbose(bool verbose);

// Remet tous les compteurs a zero (utile pour relancer les tests depuis un menu).
void resetTests();

// Cloture la derniere section, affiche le bilan global et renvoie le nombre d'echecs.
int printSummary();

// Verifie qu'une instruction leve l'exception attendue.
#define CHECK_THROWS(statement, ExceptionType, name)                 \
    do {                                                             \
        bool thrownAsExpected = false;                               \
        try { statement; }                                           \
        catch (const ExceptionType&) { thrownAsExpected = true; }    \
        catch (...) { }                                              \
        check(thrownAsExpected, name);                               \
    } while (0)

// Verifie qu'une instruction ne leve aucune exception.
#define CHECK_NO_THROW(statement, name)                              \
    do {                                                             \
        bool noException = true;                                     \
        try { statement; }                                           \
        catch (...) { noException = false; }                         \
        check(noException, name);                                    \
    } while (0)
