#include "BrigadeService.h"
#include "Master.h"
#include <stdexcept>
#include <utility>
#include <optional>

BrigadeService::BrigadeService(Brigade& brigade, IRelWriter& writer)
    : brigade_(brigade), writer_(writer) {}

void BrigadeService::hire(std::unique_ptr<IEmployee> emp) {
    brigade_.addEmployee(std::move(emp));
}

void BrigadeService::fire(std::size_t id) {
    if (brigade_.getEmployees().find(id) == nullptr) {
        throw std::out_of_range("Employee not found for firing");
    }
    writer_.removeAll(id);
    brigade_.removeEmployee(id);
}

void BrigadeService::promote(std::size_t id, double newQuality) {
    IEmployee* emp = brigade_.getEmployees().find(id);
    if (!emp) {
        throw std::out_of_range("Employee not found for promotion");
    }
    if (emp->getType() != "Worker") {
        throw std::logic_error("Only a Worker can be promoted to Master");
    }

    const std::string name = emp->getName();
    const int age = emp->getAge();

    std::optional<std::size_t> assignedSiteId;
    for (const auto& [siteId, site] : brigade_.getWorkSites()) {
        if (site->hasEmployee(id)) {
            assignedSiteId = siteId;
            break;
        }
    }

    brigade_.removeEmployee(id);

    auto promoted = std::make_unique<Master>(id, name, age, newQuality);
    brigade_.addEmployee(std::move(promoted));

    if (assignedSiteId.has_value()) {
        brigade_.getWorkSites().find(*assignedSiteId)->addEmployee(id);
    }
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
