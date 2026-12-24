#include "BaseEmployee.h"
#include <stdexcept>
#include <utility>

BaseEmployee::BaseEmployee(std::size_t id, std::string name, int age, std::string type)
    : id_(id), name_(std::move(name)), age_(age), type_(std::move(type)) {
    if (name_.empty()) {
        throw std::invalid_argument("Employee name cannot be empty");
    }
    if (age_ < 18 || age_ > 100) {
        throw std::out_of_range("Employee age must be between 18 and 100");
    }
    if (type_.empty()) {
        throw std::invalid_argument("Employee type cannot be empty");
    }
}

std::size_t BaseEmployee::getId() const {
    return id_;
}

const std::string& BaseEmployee::getName() const {
    return name_;
}

int BaseEmployee::getAge() const {
    return age_;
}

const std::string& BaseEmployee::getType() const {
    return type_;
}
