#ifndef CRR_PRICER_H
#define CRR_PRICER_H

#include "BinaryTree.h"
#include "Option.h"

class CRRPricer {
private:
    Option* _option; // Non-owning: the option must outlive the pricer.
    int _depth;
    double _asset_price;
    double _up;
    double _down;
    double _interest_rate; // R is a return PER STEP, not an annual rate.
    double _probability;
    BinaryTree<double> _tree;
    bool _computed;

    double assetPrice(int n, int i) const;
    double closedFormPrice() const;

public:
    CRRPricer(Option* option, int depth, double asset_price,
              double up, double down, double interest_rate);

    void compute();
    double get(int n, int i);
    double operator()(bool closed_form = false);
};

#endif