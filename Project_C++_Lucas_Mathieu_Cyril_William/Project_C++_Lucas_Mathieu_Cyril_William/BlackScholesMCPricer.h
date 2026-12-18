#pragma once

#include <vector>

#include "Option.h"

class BlackScholesMCPricer {
public:
    BlackScholesMCPricer(Option* option, double initial_price,
                         double interest_rate, double volatility);

    // Nombre de trajectoires deja generees pour estimer le prix.
    int getNbPaths() const;

    // Genere nb_paths nouvelles trajectoires et met a jour l'estimation.
    void generate(int nb_paths);

    // Estimation courante du prix (exception si aucune trajectoire generee).
    double operator()() const;

    // Intervalle de confiance a 95% : {borne inf, borne sup}.
    std::vector<double> confidenceInterval() const;

private:
    Option* _option;
    double _initial_price;
    double _interest_rate;
    double _volatility;
    std::vector<double> _timeSteps;   // dates t1, ..., tm (m = 1 pour une europeenne)
    int _nbPaths;
    double _sum;          // somme des payoffs actualises
    double _sumSquares;   // somme des carres des payoffs actualises
};
