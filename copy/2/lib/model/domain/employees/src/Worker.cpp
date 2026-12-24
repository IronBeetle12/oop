#include "Worker.h"
#include "Add.h"
#include <cmath>
#include <stdexcept>
#include <utility>

Worker::Worker(std::size_t id, std::string name, int age, int additive)
    : BaseEmployee(id, std::move(name), age, "Worker"),
      contribution_(std::make_unique<Add>(additive)) {}

double Worker::getQuality() const {
    return contribution_->apply(0.0);
}

void Worker::setQuality(double value) {
    if (!std::isfinite(value)) {
        throw std::invalid_argument("Quality must be integer");
    }
    if (value < 1 || value > 10) {
        throw std::out_of_range("Quality must be between 1 and 10");
    }
    contribution_ = std::make_unique<Add>(static_cast<int>(value));
}

const IContribution& Worker::getContribution() const {
    return *contribution_;
}
