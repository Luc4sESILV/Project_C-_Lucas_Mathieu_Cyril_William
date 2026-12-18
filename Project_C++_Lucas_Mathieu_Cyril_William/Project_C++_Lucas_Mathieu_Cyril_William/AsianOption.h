#ifndef ASIAN_OPTION_H
#define ASIAN_OPTION_H

#include "Option.h"

class AsianOption : public Option {
private:
    std::vector<double> _time_steps;
    static double validateCalendar(const std::vector<double>& time_steps);

public:
    explicit AsianOption(std::vector<double> time_steps);
    std::vector<double> getTimeSteps() const;

    // An override remains virtual in C++, even without repeating "virtual".
    double payoffPath(std::vector<double> path) const override;
    bool isAsianOption() const override;
};

#endif
