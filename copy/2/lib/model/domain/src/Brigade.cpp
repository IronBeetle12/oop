#include "Brigade.h"
#include <stdexcept>
#include <utility>

std::size_t Brigade::getId() const {
    return id_;
}

std::size_t Brigade::getEmployeeCount() const {
    return employees_.size();
}

bool Brigade::isForeman(std::size_t id) const {
    return foremanId_ != 0 && foremanId_ == id;
}

void Brigade::setForeman(std::size_t id) {
    if (id != 0 && employees_.find(id) == nullptr) {
        throw std::out_of_range("Cannot set foreman: employee does not exist in brigade");
    }
    foremanId_ = id;
}

std::size_t Brigade::getForemanId() const {
    return foremanId_;
}

const Container<IEmployee>& Brigade::getEmployees() const {
    return employees_;
}

Container<IEmployee>& Brigade::getEmployees() {
    return employees_;
}

const Container<WorkSite>& Brigade::getWorkSites() const {
    return workSites_;
}

Container<WorkSite>& Brigade::getWorkSites() {
    return workSites_;
}

Relations& Brigade::relationsData() {
    return relations_;
}

const Relations& Brigade::relationsData() const {
    return relations_;
}

std::set<std::string>& Brigade::knownTypesData() {
    return knownTypes_;
}

const std::set<std::string>& Brigade::knownTypesData() const {
    return knownTypes_;
}

void Brigade::addEmployee(std::unique_ptr<IEmployee> e) {
    if (!e) {
        throw std::invalid_argument("Cannot add null employee");
    }
    const std::size_t empId = e->getId();
    const bool isEmpForeman = (e->getType() == "Foreman");

    if (isEmpForeman && foremanId_ != 0) {
        throw std::logic_error("Brigade already has a foreman");
    }

    employees_.add(std::move(e));
    if (isEmpForeman) {
        foremanId_ = empId;
    }
}

void Brigade::removeEmployee(std::size_t id) {
    if (foremanId_ == id) {
        foremanId_ = 0;
    }
    for (auto& [siteId, site] : workSites_) {
        site->removeEmployee(id);
    }
    relations_.erase(id);
    for (auto& [empId, typesMap] : relations_) {
        for (auto& [type, peers] : typesMap) {
            peers.erase(id);
        }
    }
    employees_.remove(id);
}

void Brigade::addWorkSite(std::unique_ptr<WorkSite> w) {
    workSites_.add(std::move(w));
}

void Brigade::removeWorkSite(std::size_t id) {
    workSites_.remove(id);
}
