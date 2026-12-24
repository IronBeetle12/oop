#include "ForemanMapper.h"
#include "Foreman.h"
#include <stdexcept>

const std::string& ForemanMapper::getType() const {
    static const std::string kType = "Foreman";
    return kType;
}

EmployeeDTO ForemanMapper::toDTO(const IEmployee& e) const {
    if (e.getType() != getType()) {
        throw std::invalid_argument("ForemanMapper received non-Foreman employee");
    }
    return EmployeeDTO{
        .type = e.getType(),
        .id = e.getId(),
        .name = e.getName(),
        .age = e.getAge(),
        .value = 0.0
    };
}

std::unique_ptr<IEmployee> ForemanMapper::fromDTO(const EmployeeDTO& d) const {
    if (d.type != getType()) {
        throw std::invalid_argument("ForemanMapper received invalid DTO type");
    }
    return std::make_unique<Foreman>(d.id, d.name, d.age);
}
