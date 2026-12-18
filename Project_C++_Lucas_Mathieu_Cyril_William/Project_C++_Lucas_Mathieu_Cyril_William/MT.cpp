#include "MT.h"

// A fixed seed makes runs reproducible on the same standard library.
// The subject permits no extra public member: there is no public seed setter.
MT::MT()
    : _engine(std::mt19937::default_seed), _uniform(0.0, 1.0), _normal(0.0, 1.0) {
}

MT& MT::instance() {
    static MT generator;
    return generator;
}

double MT::rand_unif() {
    MT& generator = instance();
    return generator._uniform(generator._engine);
}

double MT::rand_norm() {
    MT& generator = instance();
    return generator._normal(generator._engine);
}
