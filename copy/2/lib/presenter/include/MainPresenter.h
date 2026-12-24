#pragma once
#include "IMainView.h"
#include "Model.h"
#include <cstddef>
#include <string>

class MainPresenter {
private:
    Model& model_;
    IMainView& view_;

public:
    MainPresenter(Model& model, IMainView& view);

    void createWorkSite(double volume);
    void updateWorkSite(std::size_t siteId, double volume);
    void assignEmployeeToSite(std::size_t empId, std::size_t siteId);
    void removeEmployeeFromSite(std::size_t empId, std::size_t siteId);

    void hireWorker(std::size_t id, const std::string& name, int age, int additive);
    void hireMaster(std::size_t id, const std::string& name, int age, double mult);
    void hireForeman(std::size_t id, const std::string& name, int age);
    void fireEmployee(std::size_t empId);

    void requestSiteOutput(std::size_t siteId);
    void requestAllTasksCompleted();
    void requestProblemSite();
    void simulateDay();

    void changeEmployeeQuality(std::size_t empId, double newQuality);
    void addFriend(std::size_t a, std::size_t b);
    void addEnemy(std::size_t a, std::size_t b);
    void promoteWorker(std::size_t empId, double newQuality);

    void saveState(const std::string& filePath);
    void loadState(const std::string& filePath);
    void refreshEmployeesList();
    void refreshWorkSitesList();
};
