#include "RandomGenerator.h"
#include <stdexcept>

StdRandomGenerator::StdRandomGenerator() : rng_(std::random_device{}()) {}

std::size_t StdRandomGenerator::uniformSize(std::size_t lo, std::size_t hi) {
    if (lo > hi) {
        throw std::invalid_argument("Invalid range for uniformSize");
    }
    std::uniform_int_distribution<std::size_t> dist(lo, hi);
    return dist(rng_);
}

double StdRandomGenerator::uniformReal(double lo, double hi) {
    if (lo > hi) {
        throw std::invalid_argument("Invalid range for uniformReal");
    }
    std::uniform_real_distribution<double> dist(lo, hi);
    return dist(rng_);
}
