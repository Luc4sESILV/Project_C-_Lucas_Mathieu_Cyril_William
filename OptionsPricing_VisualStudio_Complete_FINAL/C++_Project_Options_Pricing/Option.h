#pragma once

#include <vector>

// Classe abstraite de base pour toutes les options.
class Option {
public:
    explicit Option(double expiry);
    virtual ~Option() {}

    double getExpiry() const;

    // Fonction de payoff h de l'option (dependant du prix final).
    virtual double payoff(double z) const = 0;

    // Payoff d'une trajectoire (S_t1, ..., S_tm).
    // Par defaut : h(S_tm), c'est-a-dire payoff(dernier prix).
    virtual double payoffPath(const std::vector<double>& path) const;

    virtual bool isAsianOption() const;
    virtual bool isAmericanOption() const;

private:
    double _expiry;
};
