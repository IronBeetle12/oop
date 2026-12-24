#pragma once
#include "ViewModels.h"
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

class IMainView {
public:
    virtual ~IMainView() = default;

    virtual void run() = 0;
    virtual void showMessage(const std::string& message) = 0;
    virtual void showError(const std::string& error) = 0;

    virtual void showEmployees(const std::vector<EmployeeViewModel>& employees) = 0;
    virtual void showWorkSites(const std::vector<WorkSiteViewModel>& sites) = 0;
    virtual void showSiteOutput(std::size_t siteId, double output) = 0;
    virtual void showAllTasksCompleted(bool completed) = 0;
    virtual void showProblemSite(std::optional<std::size_t> siteId) = 0;
};
