#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

struct EmployeeViewModel {
    std::size_t id = 0;
    std::string type;
    std::string name;
    int age = 0;
    std::optional<double> quality;
    std::optional<std::size_t> workSiteId;
    std::vector<std::size_t> friendIds;
    std::vector<std::size_t> enemyIds;
};

struct WorkSiteViewModel {
    std::size_t id = 0;
    double volume = 0.0;
    double dailyOutput = 0.0;
    bool completed = false;
    std::vector<std::size_t> employeeIds;
};
