#pragma once
#include <cstddef>

class IRandomGenerator {
public:
    virtual ~IRandomGenerator() = default;

    virtual std::size_t uniformSize(std::size_t lo, std::size_t hi) = 0;
    virtual double uniformReal(double lo, double hi) = 0;
};
