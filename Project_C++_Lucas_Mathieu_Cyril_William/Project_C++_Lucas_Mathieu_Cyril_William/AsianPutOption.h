#ifndef ASIAN_PUT_OPTION_H
#define ASIAN_PUT_OPTION_H

#include "AsianOption.h"

class AsianPutOption : public AsianOption {
private:
    double _strike;

public:
    AsianPutOption(std::vector<double> time_steps, double strike);
    double payoff(double z) const override;
};

#endif
