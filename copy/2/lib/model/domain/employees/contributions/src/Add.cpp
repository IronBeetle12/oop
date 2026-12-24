#include "Add.h"
#include <stdexcept>

Add::Add(int additive) : additive_(additive) {
    if (additive_ < 1 || additive_ > 10) {
        throw std::out_of_range("Additive contribution for Worker must be in range [1..10]");
    }
}

double Add::apply(double base) const {
    return base + static_cast<double>(additive_);
}

int Add::getPriority() const {
    return 1;
}
