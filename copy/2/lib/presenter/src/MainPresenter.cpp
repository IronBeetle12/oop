#include "MainPresenter.h"
#include "Foreman.h"
#include "IQuality.h"
#include "Master.h"
#include "Worker.h"
#include <exception>
#include <memory>
#include <stdexcept>

MainPresenter::MainPresenter(Model& model, IMainView& view)
    : model_(model), view_(view) {}

void MainPresenter::createWorkSite(double volume) {
    try {
        const std::size_t id = model_.workSites().createWorkSite(volume);
        view_.showMessage("Work site #" + std::to_string(id) + " created successfully");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::updateWorkSite(std::size_t siteId, double volume) {
    try {
        model_.workSites().updateWorkSite(siteId, volume);
        view_.showMessage("Work site #" + std::to_string(siteId) + " updated successfully");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::assignEmployeeToSite(std::size_t empId, std::size_t siteId) {
    try {
        model_.workSites().assignEmployee(empId, siteId);
        view_.showMessage("Employee #" + std::to_string(empId) + " assigned to work site #" + std::to_string(siteId));
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::removeEmployeeFromSite(std::size_t empId, std::size_t siteId) {
    try {
        model_.workSites().removeEmployee(empId, siteId);
        view_.showMessage("Employee #" + std::to_string(empId) + " removed from work site #" + std::to_string(siteId));
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::hireWorker(std::size_t id, const std::string& name, int age, int additive) {
    try {
        model_.employees().hire(std::make_unique<Worker>(id, name, age, additive));
        view_.showMessage("Worker '" + name + "' (#" + std::to_string(id) + ") hired");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::hireMaster(std::size_t id, const std::string& name, int age, double mult) {
    try {
        model_.employees().hire(std::make_unique<Master>(id, name, age, mult));
        view_.showMessage("Master '" + name + "' (#" + std::to_string(id) + ") hired");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::hireForeman(std::size_t id, const std::string& name, int age) {
    try {
        model_.employees().hire(std::make_unique<Foreman>(id, name, age));
        view_.showMessage("Foreman '" + name + "' (#" + std::to_string(id) + ") appointed");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::fireEmployee(std::size_t empId) {
    try {
        model_.employees().fire(empId);
        view_.showMessage("Employee #" + std::to_string(empId) + " fired");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::requestSiteOutput(std::size_t siteId) {
    try {
        const double output = model_.calculateSiteOutput(siteId);
        view_.showSiteOutput(siteId, output);
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::requestAllTasksCompleted() {
    try {
        const bool completed = model_.areAllTasksCompleted();
        view_.showAllTasksCompleted(completed);
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::requestProblemSite() {
    try {
        const auto worstId = model_.findProblemSite();
        view_.showProblemSite(worstId);
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::simulateDay() {
    try {
        model_.simulateDay();
        view_.showMessage("Workday simulated: remaining volumes and relations updated");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::changeEmployeeQuality(std::size_t empId, double newQuality) {
    try {
        IEmployee* emp = const_cast<Brigade&>(model_.getBrigade()).getEmployees().find(empId);
        if (!emp) {
            throw std::out_of_range("Employee #" + std::to_string(empId) + " not found");
        }
        auto* qualityEmp = dynamic_cast<IQuality*>(emp);
        if (!qualityEmp) {
            throw std::logic_error("Quality cannot be modified for this employee type");
        }
        qualityEmp->setQuality(newQuality);
        view_.showMessage("Quality updated for employee #" + std::to_string(empId));
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::addFriend(std::size_t a, std::size_t b) {
    try {
        model_.relations().addFriend(a, b);
        view_.showMessage("Employees #" + std::to_string(a) + " and #" + std::to_string(b) + " are now friends");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::addEnemy(std::size_t a, std::size_t b) {
    try {
        model_.relations().addEnemy(a, b);
        view_.showMessage("Employees #" + std::to_string(a) + " and #" + std::to_string(b) + " are now enemies");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::promoteWorker(std::size_t empId, double newQuality) {
    try {
        model_.employees().promote(empId, newQuality);
        view_.showMessage("Worker #" + std::to_string(empId) + " promoted to Master");
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::saveState(const std::string& filePath) {
    try {
        if (model_.save(filePath)) {
            view_.showMessage("State saved successfully to '" + filePath + "'");
        } else {
            view_.showError("Failed to save state to '" + filePath + "'");
        }
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::loadState(const std::string& filePath) {
    try {
        if (model_.load(filePath)) {
            view_.showMessage("State loaded successfully from '" + filePath + "'");
        } else {
            view_.showError("Failed to load state from '" + filePath + "'");
        }
    } catch (const std::exception& ex) {
        view_.showError(ex.what());
    }
}

void MainPresenter::refreshEmployeesList() {
    const Brigade& brigade = model_.getBrigade();
    const IRelReader& reader = model_.getRelReader();

    std::vector<EmployeeViewModel> list;
    list.reserve(brigade.getEmployeeCount());

    for (const auto& [id, emp] : brigade.getEmployees()) {
        EmployeeViewModel vm;
        vm.id = emp->getId();
        vm.type = emp->getType();
        vm.name = emp->getName();
        vm.age = emp->getAge();

        if (const auto* q = dynamic_cast<const IQuality*>(emp.get())) {
            vm.quality = q->getQuality();
        }
        vm.workSiteId = model_.workSites().findSiteOf(id);

        const auto& friends = reader.get(id, "friend");
        vm.friendIds.assign(friends.begin(), friends.end());

        const auto& enemies = reader.get(id, "enemy");
        vm.enemyIds.assign(enemies.begin(), enemies.end());

        list.push_back(std::move(vm));
    }

    view_.showEmployees(list);
}

void MainPresenter::refreshWorkSitesList() {
    const Brigade& brigade = model_.getBrigade();

    std::vector<WorkSiteViewModel> list;
    list.reserve(brigade.getWorkSites().size());

    for (const auto& [id, site] : brigade.getWorkSites()) {
        WorkSiteViewModel vm;
        vm.id = site->getId();
        vm.volume = site->getVolume();
        vm.dailyOutput = model_.calculateSiteOutput(id);
        vm.completed = site->isCompleted();

        const auto& ids = site->getEmployeeIds();
        vm.employeeIds.assign(ids.begin(), ids.end());

        list.push_back(std::move(vm));
    }

    view_.showWorkSites(list);
}
