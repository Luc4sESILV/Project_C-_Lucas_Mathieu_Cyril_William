#pragma once

#include <random>

// Singleton encapsulant un unique generateur Mersenne Twister pour tout le programme.
class MT {
public:
    static double rand_unif();   // U([0,1])
    static double rand_norm();   // N(0,1)

private:
    MT();
    MT(const MT&) = delete;
    MT& operator=(const MT&) = delete;

    static MT& instance();

    std::mt19937 _generator;
    std::uniform_real_distribution<double> _unif;
    std::normal_distribution<double> _norm;
};
