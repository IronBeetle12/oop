#include "MasterMapper.h"
#include "Master.h"
#include <stdexcept>

const std::string& MasterMapper::getType() const {
    static const std::string kType = "Master";
    return kType;
}

EmployeeDTO MasterMapper::toDTO(const IEmployee& e) const {
    if (e.getType() != getType()) {
        throw std::invalid_argument("MasterMapper received non-Master employee");
    }
    const auto& quality = dynamic_cast<const IQuality&>(e);
    return EmployeeDTO{
        .type = e.getType(),
        .id = e.getId(),
        .name = e.getName(),
        .age = e.getAge(),
        .value = quality.getQuality()
    };
}

std::unique_ptr<IEmployee> MasterMapper::fromDTO(const EmployeeDTO& d) const {
    if (d.type != getType()) {
        throw std::invalid_argument("MasterMapper received invalid DTO type");
    }
    return std::make_unique<Master>(d.id, d.name, d.age, d.value);
}
