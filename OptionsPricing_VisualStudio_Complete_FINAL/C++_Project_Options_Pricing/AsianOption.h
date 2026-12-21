#pragma once

#include <vector>

#include "Option.h"

class AsianOption : public Option {
public:
    explicit AsianOption(const std::vector<double>& timeSteps);
    virtual ~AsianOption() {}

    const std::vector<double>& getTimeSteps() const;

    // h(S_t1, ..., S_tm) = h( moyenne des S_tk )
    double payoffPath(const std::vector<double>& path) const override;

    bool isAsianOption() const override;

private:
    std::vector<double> _timeSteps;
};
