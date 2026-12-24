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
    if (!std::isfinite(value) || std::floor(value) != value) {
        throw std::invalid_argument("Worker quality must be an integer value");
    }
    contribution_ = std::make_unique<Add>(static_cast<int>(value));
}
