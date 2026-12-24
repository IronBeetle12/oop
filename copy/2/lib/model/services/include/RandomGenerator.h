#pragma once
#include "IRandomGenerator.h"
#include <random>

class StdRandomGenerator : public IRandomGenerator {
private:
    std::mt19937 rng_;

public:
    StdRandomGenerator();

    std::size_t uniformSize(std::size_t lo, std::size_t hi) override;
    double uniformReal(double lo, double hi) override;
};
