
#include "WorkSite.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

WorkSite::WorkSite(std::size_t id, double volume)
    : id_(id), volume_(volume) {
    if (!std::isfinite(volume_) || volume_ < 0.0) {
        throw std::invalid_argument("WorkSite volume cannot be negative");
    }
}

std::size_t WorkSite::getId() const {
    return id_;
}

double WorkSite::getVolume() const {
    return volume_;
}

void WorkSite::setVolume(double volume) {
    if (!std::isfinite(volume) || volume < 0.0) {
        throw std::invalid_argument("WorkSite volume cannot be negative");
    }
    volume_ = volume;
}

const std::set<std::size_t>& WorkSite::getEmployeeIds() const {
    return employeeIds_;
}

bool WorkSite::hasEmployee(std::size_t id) const {
    return employeeIds_.contains(id);
}

void WorkSite::addEmployee(std::size_t id) {
    employeeIds_.insert(id);
}

void WorkSite::removeEmployee(std::size_t id) {
    employeeIds_.erase(id);
}

void WorkSite::applyProgress(double amount) {
    if (!std::isfinite(amount) || amount < 0.0) {
        throw std::invalid_argument("Progress amount cannot be negative");
    }
    volume_ = std::max(0.0, volume_ - amount);
}

bool WorkSite::isCompleted() const {
    return volume_ <= 1e-9;
}
