#pragma once
#include "Brigade.h"
#include <optional>

class WorkSiteService {
private:
    Brigade& brigade_;

public:
    explicit WorkSiteService(Brigade& brigade);

    std::size_t createWorkSite(double volume);
    void updateWorkSite(std::size_t id, double volume);
    void assignEmployee(std::size_t empId, std::size_t siteId);
    void removeEmployee(std::size_t empId, std::size_t siteId);
    std::optional<std::size_t> findSiteOf(std::size_t empId) const;
};
