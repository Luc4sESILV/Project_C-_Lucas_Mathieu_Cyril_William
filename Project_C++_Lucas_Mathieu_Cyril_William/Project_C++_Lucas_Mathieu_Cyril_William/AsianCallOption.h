#ifndef ASIAN_CALL_OPTION_H
#define ASIAN_CALL_OPTION_H

#include "AsianOption.h"

class AsianCallOption : public AsianOption {
private:
    double _strike;

public:
    AsianCallOption(std::vector<double> time_steps, double strike);
    double payoff(double z) const override;
};

#endif
