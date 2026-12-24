#pragma once
#include "IEmployeeMapper.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class MapperService {
private:
    std::unordered_map<std::string, std::unique_ptr<IEmployeeMapper>> mappers_;
public:
    void registerMapper(std::unique_ptr<IEmployeeMapper> mapper);
    const IEmployeeMapper& getMapper(const std::string& type) const;
    EmployeeDTO createDTO(const IEmployee& e) const;
    std::unique_ptr<IEmployee> create(const EmployeeDTO& dto) const;
    std::vector<std::string> names() const;
};
