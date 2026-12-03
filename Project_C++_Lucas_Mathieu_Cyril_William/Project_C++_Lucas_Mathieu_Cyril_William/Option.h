
#ifndef OPTION_H
#define OPTION_H

#include <vector>

class Option {

private:
    double _expiry;

public:
    // Constructor
    Option(double expiry);

    // Getter
    double getExpiry() const;

    // Pure virtual payoff function
    virtual double payoff(double z) const = 0;

    // Default path payoff: a European contract only needs the last value.
    virtual double payoffPath(std::vector<double> path) const;
    virtual bool isAsianOption() const;
    virtual bool isAmericanOption() const;

    // Virtual destructor
    virtual ~Option() = default;
};

#endif
