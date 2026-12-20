#pragma once

#include <vector>

#include "AsianOption.h"

class AsianCallOption : public AsianOption {
public:
    AsianCallOption(const std::vector<double>& timeSteps, double strike);

    double payoff(double z) const override;

private:
    double _strike;
};
