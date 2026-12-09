#ifndef MT_H
#define MT_H

#include <random>

class MT {
private:
    std::mt19937 _engine;
    std::uniform_real_distribution<double> _uniform;
    std::normal_distribution<double> _normal;

    MT();
    MT(const MT&) = delete;
    MT& operator=(const MT&) = delete;
    MT(MT&&) = delete;
    MT& operator=(MT&&) = delete;
    static MT& instance();

public:
    static double rand_unif();
    static double rand_norm();
};

#endif
