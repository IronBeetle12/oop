#pragma once
#include "IMainView.h"
#include "MainPresenter.h"

class ConsoleView : public IMainView {
private:
    MainPresenter* presenter_{nullptr};

    void printMenu() const;
    void handleMenuChoice(int choice);

public:
    void setPresenter(MainPresenter& presenter);

    void run() override;
    void showMessage(const std::string& message) override;
    void showError(const std::string& error) override;

    void showEmployees(const std::vector<EmployeeViewModel>& employees) override;
    void showWorkSites(const std::vector<WorkSiteViewModel>& sites) override;
    void showSiteOutput(std::size_t siteId, double output) override;
    void showAllTasksCompleted(bool completed) override;
    void showProblemSite(std::optional<std::size_t> siteId) override;
};
