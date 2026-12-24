#pragma once
#include "IEmployee.h"
#include "EmployeeDTO.h"
#include <memory>
#include <string>

class IEmployeeMapper {
public:
    virtual ~IEmployeeMapper() = default;

    virtual const std::string& getType() const = 0;
    virtual EmployeeDTO toDTO(const IEmployee& e) const = 0;
    virtual std::unique_ptr<IEmployee> fromDTO(const EmployeeDTO& d) const = 0;
};
