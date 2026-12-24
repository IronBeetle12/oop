#include "Foreman.h"
#include <utility>

Foreman::Foreman(std::size_t id, std::string name, int age)
    : BaseEmployee(id, std::move(name), age, "Foreman") {}
