#include "ConsoleView.h"
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

template <typename T>
T readNumber(const std::string& prompt) {
    T value{};
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) {
            throw std::runtime_error("Input stream closed (EOF)");
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "[Input Error] Expected a valid number. Please try again.\n";
    }
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Input stream closed (EOF)");
    }
    return line;
}

} // namespace

void ConsoleView::setPresenter(MainPresenter& presenter) {
    presenter_ = &presenter;
}

void ConsoleView::run() {
    if (!presenter_) {
        throw std::logic_error("Presenter is not attached to ConsoleView");
    }

    while (true) {
        printMenu();
        const int choice = readNumber<int>("Select an action: ");
        if (choice == 0) {
            showMessage("Exiting application.");
            break;
        }
        handleMenuChoice(choice);
    }
}

void ConsoleView::printMenu() const {
    std::cout << "\n=== BRIGADE MANAGEMENT SYSTEM (Variant 25) ===\n"
              << "1.  Hire Worker\n"
              << "2.  Hire Master\n"
              << "3.  Appoint Foreman\n"
              << "4.  Fire Employee\n"
              << "5.  Change Employee Quality (Worker/Master)\n"
              << "6.  Promote Worker to Master\n"
              << "7.  Add Friend / Enemy\n"
              << "8.  Create Work Site\n"
              << "9.  Update Work Site Volume\n"
              << "10. Assign Employee to Work Site\n"
              << "11. Remove Employee from Work Site\n"
              << "12. Show All Employees\n"
              << "13. Show All Work Sites\n"
              << "14. Calculate Work Site Output\n"
              << "15. Check If All Tasks Will Complete Today\n"
              << "16. Find Most Problematic Work Site\n"
              << "17. Simulate Workday\n"
              << "18. Save State to JSON\n"
              << "19. Load State from JSON\n"
              << "0.  Exit\n";
}

void ConsoleView::handleMenuChoice(int choice) {
    switch (choice) {
        case 1: {
            const auto id = readNumber<std::size_t>("Worker ID: ");
            const auto name = readLine("Name: ");
            const auto age = readNumber<int>("Age: ");
            const auto add = readNumber<int>("Additive contribution [1..10]: ");
            presenter_->hireWorker(id, name, age, add);
            break;
        }
        case 2: {
            const auto id = readNumber<std::size_t>("Master ID: ");
            const auto name = readLine("Name: ");
            const auto age = readNumber<int>("Age: ");
            const auto mult = readNumber<double>("Multiplicative contribution (1..5]: ");
            presenter_->hireMaster(id, name, age, mult);
            break;
        }
        case 3: {
            const auto id = readNumber<std::size_t>("Foreman ID: ");
            const auto name = readLine("Name: ");
            const auto age = readNumber<int>("Age: ");
            presenter_->hireForeman(id, name, age);
            break;
        }
        case 4: {
            const auto id = readNumber<std::size_t>("Employee ID to fire: ");
            presenter_->fireEmployee(id);
            break;
        }
        case 5: {
            const auto id = readNumber<std::size_t>("Employee ID: ");
            const auto q = readNumber<double>("New quality value: ");
            presenter_->changeEmployeeQuality(id, q);
            break;
        }
        case 6: {
            const auto id = readNumber<std::size_t>("Worker ID to promote: ");
            const auto q = readNumber<double>("New Master quality multiplier (1..5]: ");
            presenter_->promoteWorker(id, q);
            break;
        }
        case 7: {
            const auto type = readNumber<int>("Relation type (1 - Friend, 2 - Enemy): ");
            const auto a = readNumber<std::size_t>("First employee ID: ");
            const auto b = readNumber<std::size_t>("Second employee ID: ");
            if (type == 1) {
                presenter_->addFriend(a, b);
            } else if (type == 2) {
                presenter_->addEnemy(a, b);
            } else {
                showError("Unknown relation type.");
            }
            break;
        }
        case 8: {
            const auto vol = readNumber<double>("Required work volume: ");
            presenter_->createWorkSite(vol);
            break;
        }
        case 9: {
            const auto id = readNumber<std::size_t>("Work site ID: ");
            const auto vol = readNumber<double>("New work volume: ");
            presenter_->updateWorkSite(id, vol);
            break;
        }
        case 10: {
            const auto empId = readNumber<std::size_t>("Employee ID: ");
            const auto siteId = readNumber<std::size_t>("Target work site ID: ");
            presenter_->assignEmployeeToSite(empId, siteId);
            break;
        }
        case 11: {
            const auto empId = readNumber<std::size_t>("Employee ID: ");
            const auto siteId = readNumber<std::size_t>("Work site ID: ");
            presenter_->removeEmployeeFromSite(empId, siteId);
            break;
        }
        case 12:
            presenter_->refreshEmployeesList();
            break;
        case 13:
            presenter_->refreshWorkSitesList();
            break;
        case 14: {
            const auto siteId = readNumber<std::size_t>("Work site ID: ");
            presenter_->requestSiteOutput(siteId);
            break;
        }
        case 15:
            presenter_->requestAllTasksCompleted();
            break;
        case 16:
            presenter_->requestProblemSite();
            break;
        case 17:
            presenter_->simulateDay();
            break;
        case 18: {
            const auto path = readLine("File path to save (e.g., brigade.json): ");
            presenter_->saveState(path);
            break;
        }
        case 19: {
            const auto path = readLine("File path to load: ");
            presenter_->loadState(path);
            break;
        }
        default:
            showError("Invalid menu option.");
            break;
    }
}

void ConsoleView::showMessage(const std::string& message) {
    std::cout << "[OK] " << message << '\n';
}

void ConsoleView::showError(const std::string& error) {
    std::cout << "[ERROR] " << error << '\n';
}

void ConsoleView::showEmployees(const std::vector<EmployeeViewModel>& employees) {
    if (employees.empty()) {
        std::cout << "No employees in the brigade.\n";
        return;
    }
    std::cout << "\n--- Brigade Employees ---\n";
    for (const auto& e : employees) {
        std::cout << "ID: " << e.id << " | " << e.type << " | " << e.name
                  << " (Age: " << e.age << ")";
        if (e.quality.has_value()) {
            std::cout << " | Quality: " << *e.quality;
        }
        if (e.workSiteId.has_value()) {
            std::cout << " | Site: #" << *e.workSiteId;
        }
        if (!e.friendIds.empty()) {
            std::cout << " | Friends: [";
            for (std::size_t i = 0; i < e.friendIds.size(); ++i) {
                std::cout << e.friendIds[i] << (i + 1 < e.friendIds.size() ? ", " : "");
            }
            std::cout << "]";
        }
        if (!e.enemyIds.empty()) {
            std::cout << " | Enemies: [";
            for (std::size_t i = 0; i < e.enemyIds.size(); ++i) {
                std::cout << e.enemyIds[i] << (i + 1 < e.enemyIds.size() ? ", " : "");
            }
            std::cout << "]";
        }
        std::cout << '\n';
    }
}

void ConsoleView::showWorkSites(const std::vector<WorkSiteViewModel>& sites) {
    if (sites.empty()) {
        std::cout << "No work sites created yet.\n";
        return;
    }
    std::cout << "\n--- Work Sites ---\n";
    for (const auto& s : sites) {
        std::cout << "Site #" << s.id
                  << " | Remaining Volume: " << s.volume
                  << " | Daily Output: " << s.dailyOutput
                  << " | Status: " << (s.completed ? "Completed" : "In Progress")
                  << " | Assigned Employees: " << s.employeeIds.size() << '\n';
    }
}

void ConsoleView::showSiteOutput(std::size_t siteId, double output) {
    std::cout << "Daily output for work site #" << siteId << ": " << output << '\n';
}

void ConsoleView::showAllTasksCompleted(bool completed) {
    std::cout << (completed ? "All tasks on all work sites will be completed today!\n"
                            : "There are still unfinished tasks remaining.\n");
}

void ConsoleView::showProblemSite(std::optional<std::size_t> siteId) {
    if (siteId.has_value()) {
        std::cout << "Most problematic work site: #" << *siteId << '\n';
    } else {
        std::cout << "No unfinished work sites found.\n";
    }
}
