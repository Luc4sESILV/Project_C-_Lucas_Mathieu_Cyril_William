#include <iostream>
#include <limits>

#include "Demos.h"
#include "Tests.h"
#include "TestUtils.h"

int main()
{
    for (;;) {
        std::cout << "\n========================================\n"
                  << "      OPTIONS PRICING - MENU\n"
                  << "========================================\n"
                  << "1. Demo pricing (Black-Scholes / CRR / Monte-Carlo)\n"
                  << "2. Demo coherence financiere (avec Monte-Carlo)\n"
                  << "3. Tous les tests unitaires\n"
                  << "0. Quitter\n"
                  << "Votre choix : ";
        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            std::cout << "Saisie invalide.\n";
            continue;
        }

        try {
            switch (choice) {
            case 1: runPricingDemo(); break;
            case 2: runCoherenceDemo(); break;
            case 3:
                resetTests();
                runOptionTests();
                runBlackScholesTests();
                runBinaryTreeTests();
                runCRRPricerTests();
                runAmericanTests();
                printSummary();
                break;
            case 0: return 0;
            default: std::cout << "Choix inconnu.\n"; break;
            }
        }
        catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << "\n";
        }
    }
    return 0;
}
