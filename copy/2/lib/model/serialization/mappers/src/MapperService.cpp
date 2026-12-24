#include "MapperService.h"
#include <stdexcept>
#include <utility>

void MapperService::registerMapper(std::unique_ptr<IEmployeeMapper> mapper) {
    if (!mapper) {
        throw std::invalid_argument("Cannot register null mapper");
    }
    const std::string& type = mapper->getType();
    if (type.empty()) {
        throw std::invalid_argument("Mapper type cannot be empty");
    }
    mappers_[type] = std::move(mapper);
}

const IEmployeeMapper& MapperService::getMapper(const std::string& type) const {
    auto it = mappers_.find(type);
    if (it == mappers_.end()) {
        throw std::out_of_range("No mapper registered for employee type: " + type);
    }
    return *(it->second);
}

EmployeeDTO MapperService::createDTO(const IEmployee& e) const {
    return getMapper(e.getType()).toDTO(e);
}

std::unique_ptr<IEmployee> MapperService::create(const EmployeeDTO& dto) const {
    return getMapper(dto.type).fromDTO(dto);
}

std::vector<std::string> MapperService::names() const {
    std::vector<std::string> result;
    result.reserve(mappers_.size());
    for (const auto& [type, _] : mappers_) {
        result.push_back(type);
    }
    return result;
}
