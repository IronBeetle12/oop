#include "WorksiteService.h"
#include <stdexcept>

WorkSiteService::WorkSiteService(Brigade& brigade) : brigade_(brigade) {}

std::size_t WorkSiteService::createWorkSite(double volume) {
    std::size_t nextId = 1;
    for (const auto& [id, _] : brigade_.getWorkSites()) {
        if (id >= nextId) {
            nextId = id + 1;
        }
    }
    brigade_.addWorkSite(std::make_unique<WorkSite>(nextId, volume));
    return nextId;
}

void WorkSiteService::updateWorkSite(std::size_t id, double volume) {
    WorkSite* site = brigade_.getWorkSites().find(id);
    if (!site) {
        throw std::out_of_range("WorkSite not found");
    }
    site->setVolume(volume);
}

void WorkSiteService::assignEmployee(std::size_t empId, std::size_t siteId) {
    IEmployee* emp = brigade_.getEmployees().find(empId);
    if (!emp) {
        throw std::out_of_range("Employee not found");
    }
    WorkSite* targetSite = brigade_.getWorkSites().find(siteId);
    if (!targetSite) {
        throw std::out_of_range("Target WorkSite not found");
    }
    if (auto currentSiteId = findSiteOf(empId); currentSiteId.has_value()) {
        if (*currentSiteId == siteId) {
            return;
        }
        brigade_.getWorkSites().find(*currentSiteId)->removeEmployee(empId);
    }
    targetSite->addEmployee(empId);
}

void WorkSiteService::removeEmployee(std::size_t empId, std::size_t siteId) {
    WorkSite* site = brigade_.getWorkSites().find(siteId);
    if (!site) {
        throw std::out_of_range("WorkSite not found");
    }
    if (!site->hasEmployee(empId)) {
        throw std::out_of_range("Employee is not assigned to this WorkSite");
    }
    site->removeEmployee(empId);
}

std::optional<std::size_t> WorkSiteService::findSiteOf(std::size_t empId) const {
    for (const auto& [siteId, site] : brigade_.getWorkSites()) {
        if (site->hasEmployee(empId)) {
            return siteId;
        }
    }
    return std::nullopt;
}
