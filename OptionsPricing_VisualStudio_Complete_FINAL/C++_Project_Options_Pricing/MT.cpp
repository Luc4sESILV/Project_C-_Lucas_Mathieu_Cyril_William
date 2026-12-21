#include "MT.h"

MT::MT()
    : _unif(0.0, 1.0), _norm(0.0, 1.0)
{
    std::random_device device;
    _generator.seed(device());
}

MT& MT::instance()
{
    static MT theInstance;   // cree au premier appel, une seule fois
    return theInstance;
}

double MT::rand_unif()
{
    MT& mt = instance();
    return mt._unif(mt._generator);
}

double MT::rand_norm()
{
    MT& mt = instance();
    return mt._norm(mt._generator);
}
