#include "BrigadeService.h"
#include "IEmployee.h"
#include "IQuality.h"
#include "Master.h"
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

BrigadeService::BrigadeService(Brigade& brigade, IRelWriter& writer)
    : brigade_(brigade), writer_(writer) {}

void BrigadeService::hire(std::unique_ptr<IEmployee> emp) {
    brigade_.addEmployee(std::move(emp));
}

void BrigadeService::fire(std::size_t id) {
    if (brigade_.getEmployees().find(id) == nullptr) {
        throw std::out_of_range("Employee not found");
    }
    writer_.removeAll(id);
    brigade_.removeEmployee(id);
}

void BrigadeService::promote(std::size_t id, double newQuality) {
    IEmployee* emp = brigade_.getEmployees().find(id);
    if (!emp) {
        throw std::out_of_range("Employee not found");
    }
    if (emp->getType() != "Worker") {
        throw std::logic_error("Only a Worker can be promoted");
    }
    auto master = std::make_unique<Master>(id, emp->getName(), emp->getAge(), newQuality);
    brigade_.getEmployees().replace(std::move(master));
    writer_.removeAll(id);
}

void BrigadeService::setForeman(std::size_t id) {
    IEmployee* emp = brigade_.getEmployees().find(id);
    if (!emp) {
        throw std::out_of_range("Employee not found");
    }
    if (emp->getType() != "Foreman") {
        throw std::invalid_argument("Specified employee is not a Foreman");
    }
    brigade_.setForeman(id);
}

void BrigadeService::setQuality(std::size_t id, double value) {
    IEmployee *emp = brigade_.getEmployees().find(id);
    if (!emp) {
        throw std::out_of_range("Employee not found");
    }
    IQuality *quality = dynamic_cast<IQuality*>(emp);
    if (!quality) {
        throw std::logic_error("Employee has no quality");
    }
    quality->setQuality(value);
}
