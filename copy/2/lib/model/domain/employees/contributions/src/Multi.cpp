#include "Multi.h"
#include <cmath>
#include <stdexcept>

Multi::Multi(double multiplier) : multiplier_(multiplier) {
    if (!std::isfinite(multiplier_) || multiplier_ <= 1.0 || multiplier_ > 5.0) {
        throw std::out_of_range("Multiplicative contribution for Master must be in range (1..5]");
    }
}

double Multi::apply(double base) const {
    return base * multiplier_;
}

int Multi::getPriority() const {
    return 2;
}
