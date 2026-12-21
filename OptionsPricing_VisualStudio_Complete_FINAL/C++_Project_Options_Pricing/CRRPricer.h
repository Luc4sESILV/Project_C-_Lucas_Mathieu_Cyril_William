#pragma once

#include "BinaryTree.h"
#include "Option.h"

class CRRPricer {
public:
    CRRPricer(Option* option, int depth, double asset_price,
              double up, double down, double interest_rate);

    // Initialise U, D et R comme approximation du modele de Black-Scholes.
    CRRPricer(Option* option, int depth, double asset_price,
              double r, double volatility);

    void compute();

    // H(n, i) : valeur de l'option au pas n, noeud i.
    double get(int n, int i);

    // Condition d'exercice anticipe (options americaines uniquement).
    bool getExercise(int n, int i);

    double operator()(bool closed_form = false);

private:
    Option* _option;
    int _depth;
    double _asset_price;
    double _up;
    double _down;
    double _interest_rate;
    bool _computed;
    BinaryTree<double> _tree;
    BinaryTree<bool> _exercise;

    void initialize();                        // verifications + creation des arbres
    double stockPrice(int n, int i) const;    // S(n, i)
};
