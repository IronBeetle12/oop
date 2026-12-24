#include "WorkerMapper.h"
#include "Worker.h"
#include <cmath>
#include <stdexcept>

const std::string& WorkerMapper::getType() const {
    static const std::string kType = "Worker";
    return kType;
}

EmployeeDTO WorkerMapper::toDTO(const IEmployee& e) const {
    if (e.getType() != getType()) {
        throw std::invalid_argument("WorkerMapper received non-Worker employee");
    }
    auto& quality = dynamic_cast<const IQuality&>(e);
    return EmployeeDTO{
        .type = e.getType(),
        .id = e.getId(),
        .name = e.getName(),
        .age = e.getAge(),
        .value = quality.getQuality()
    };
}

std::unique_ptr<IEmployee> WorkerMapper::fromDTO(const EmployeeDTO& d) const {
    if (d.type != getType()) {
        throw std::invalid_argument("invalid type");
    }
    if (!std::isfinite(d.value)) {
        throw std::invalid_argument("Invalid quality");
    }
    if (d.value < 1 || d.value > 10) {
        throw std::out_of_range("Invalid quality range");
    }
    return std::make_unique<Worker>(d.id, d.name, d.age, static_cast<int>(d.value));
}
