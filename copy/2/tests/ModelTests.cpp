#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "Add.h"
#include "Brigade.h"
#include "BrigadeService.h"
#include "Container.h"
#include "EnemyPair.h"
#include "Foreman.h"
#include "ForemanMapper.h"
#include "FriendTriple.h"
#include "JsonBrigadeSerializer.h"
#include "MapperService.h"
#include "Master.h"
#include "MasterMapper.h"
#include "Model.h"
#include "Multi.h"
#include "ProblemSite.h"
#include "ProductService.h"
#include "RandomGenerator.h"
#include "RelMapper.h"
#include "RelReader.h"
#include "RelService.h"
#include "RelWriter.h"
#include "SimulationService.h"
#include "SiteOutput.h"
#include "TasksCompleted.h"
#include "WorkSite.h"
#include "Worker.h"
#include "WorkerMapper.h"
#include "WorksiteService.h"

#include <memory>
#include <cstdio>
#include <fstream>
#include <memory>
#include <stdexcept>

using Catch::Matchers::WithinRel;

namespace {

class DeterministicRandomGenerator : public IRandomGenerator {
public:
    std::size_t uniformSize(std::size_t lo, std::size_t /*hi*/) override { return lo; }
    double uniformReal(double lo, double /*hi*/) override { return lo; }
};

Model createTestModel() {
    auto mappers = std::make_unique<MapperService>();
    mappers->registerMapper(std::make_unique<WorkerMapper>());
    mappers->registerMapper(std::make_unique<MasterMapper>());
    mappers->registerMapper(std::make_unique<ForemanMapper>());

    // Удерживаем мапперы в статическом хранилище для тестов
    static MapperService staticMappers;
    static bool initialized = false;
    if (!initialized) {
        staticMappers.registerMapper(std::make_unique<WorkerMapper>());
        staticMappers.registerMapper(std::make_unique<MasterMapper>());
        staticMappers.registerMapper(std::make_unique<ForemanMapper>());
        initialized = true;
    }

    static RelMapper relMapper;
    auto serializer = std::make_unique<JsonBrigadeSerializer>(staticMappers, relMapper);
    auto rng = std::make_unique<DeterministicRandomGenerator>();

    return Model(std::move(rng), std::move(serializer));
}

} // namespace

TEST_CASE("Contributions validation and calculation", "[contributions]") {
    SECTION("Additive contribution") {
        Add add(5);
        REQUIRE_THAT(add.apply(10.0), WithinRel(15.0));

        REQUIRE_THROWS_AS(Add(0), std::out_of_range);
        REQUIRE_THROWS_AS(Add(11), std::out_of_range);
    }

    SECTION("Multiplicative contribution") {
        Multi mult(2.5);
        REQUIRE_THAT(mult.apply(10.0), WithinRel(25.0));

        REQUIRE_THROWS_AS(Multi(1.0), std::out_of_range);
        REQUIRE_THROWS_AS(Multi(5.1), std::out_of_range);
        REQUIRE_THROWS_AS(Multi(-2.0), std::out_of_range);
    }
}

TEST_CASE("Employee hierarchy and validation", "[employees]") {
    SECTION("Base validation") {
        REQUIRE_THROWS_AS(Worker(1, "", 25, 5), std::invalid_argument);
        REQUIRE_THROWS_AS(Worker(1, "Ivan", 17, 5), std::out_of_range);
        REQUIRE_THROWS_AS(Worker(1, "Ivan", 101, 5), std::out_of_range);
    }

    SECTION("Worker getters and quality") {
        Worker w(10, "Ivan", 25, 4);
        REQUIRE(w.getId() == 10);
        REQUIRE(w.getName() == "Ivan");
        REQUIRE(w.getAge() == 25);
        REQUIRE(w.getType() == "Worker");
        REQUIRE_THAT(w.getQuality(), WithinRel(4.0));

        w.setQuality(9.0);
        REQUIRE_THAT(w.getQuality(), WithinRel(9.0));
        REQUIRE_THROWS_AS(w.setQuality(4.5), std::invalid_argument);
        REQUIRE_THROWS_AS(w.setQuality(0.0), std::out_of_range);
    }

    SECTION("Master getters and quality") {
        Master m(20, "Petr", 35, 1.5);
        REQUIRE(m.getType() == "Master");
        REQUIRE_THAT(m.getQuality(), WithinRel(1.5));

        m.setQuality(4.0);
        REQUIRE_THAT(m.getQuality(), WithinRel(4.0));
        REQUIRE_THROWS_AS(m.setQuality(1.0), std::out_of_range);
    }

    SECTION("Foreman getters") {
        Foreman f(30, "Sergey", 48);
        REQUIRE(f.getType() == "Foreman");
        REQUIRE(f.getName() == "Sergey");
    }
}

TEST_CASE("Container operations and error handling", "[domain]") {
    Container<IEmployee> container;
    REQUIRE(container.size() == 0);

    REQUIRE_THROWS_AS(container.add(nullptr), std::invalid_argument);

    container.add(std::make_unique<Worker>(1, "W1", 22, 5));
    REQUIRE(container.size() == 1);
    REQUIRE(container.find(1) != nullptr);
    REQUIRE(container.find(999) == nullptr);

    const auto& constContainer = container;
    REQUIRE(constContainer.find(1) != nullptr);
    REQUIRE(constContainer.find(999) == nullptr);
    REQUIRE(constContainer.items().size() == 1);

    REQUIRE_THROWS_AS(container.add(std::make_unique<Worker>(1, "Dup", 25, 3)), std::invalid_argument);

    container.remove(1);
    REQUIRE(container.size() == 0);
    REQUIRE_THROWS_AS(container.remove(1), std::out_of_range);
}

TEST_CASE("WorkSite operations", "[domain]") {
    REQUIRE_THROWS_AS(WorkSite(1, -10.0), std::invalid_argument);

    WorkSite site(1, 50.0);
    REQUIRE(site.getId() == 1);
    REQUIRE_THAT(site.getVolume(), WithinRel(50.0));
    REQUIRE_FALSE(site.isCompleted());

    site.setVolume(40.0);
    REQUIRE_THAT(site.getVolume(), WithinRel(40.0));
    REQUIRE_THROWS_AS(site.setVolume(-5.0), std::invalid_argument);

    site.addEmployee(10);
    site.addEmployee(20);
    REQUIRE(site.hasEmployee(10));
    REQUIRE(site.getEmployeeIds().size() == 2);

    site.removeEmployee(10);
    REQUIRE_FALSE(site.hasEmployee(10));

    REQUIRE_THROWS_AS(site.applyProgress(-1.0), std::invalid_argument);
    site.applyProgress(15.0);
    REQUIRE_THAT(site.getVolume(), WithinRel(25.0));

    site.applyProgress(100.0);
    REQUIRE_THAT(site.getVolume(), WithinRel(0.0));
    REQUIRE(site.isCompleted());
}

TEST_CASE("Brigade and services management", "[services]") {
    Model model = createTestModel();

    // Hire employees
    model.employees().hire(std::make_unique<Foreman>(1, "Boss", 50));
    REQUIRE(model.getBrigade().isForeman(1));
    REQUIRE(model.getBrigade().getForemanId() == 1);
    REQUIRE_THROWS(model.employees().hire(std::make_unique<Foreman>(2, "Boss2", 45)));

    model.employees().hire(std::make_unique<Worker>(3, "W1", 25, 6));
    model.employees().hire(std::make_unique<Worker>(4, "W2", 26, 4));
    model.employees().hire(std::make_unique<Master>(5, "M1", 35, 2.0));

    // WorkSites management
    const std::size_t s1 = model.workSites().createWorkSite(100.0);
    const std::size_t s2 = model.workSites().createWorkSite(200.0);

    model.workSites().updateWorkSite(s1, 120.0);
    REQUIRE_THAT(model.getBrigade().getWorkSites().find(s1)->getVolume(), WithinRel(120.0));
    REQUIRE_THROWS(model.workSites().updateWorkSite(999, 50.0));

    // Assign and move between sites
    model.workSites().assignEmployee(3, s1);
    REQUIRE(model.workSites().findSiteOf(3) == s1);

    model.workSites().assignEmployee(3, s2); // Auto-remove from s1
    REQUIRE(model.workSites().findSiteOf(3) == s2);
    REQUIRE_FALSE(model.getBrigade().getWorkSites().find(s1)->hasEmployee(3));

    model.workSites().removeEmployee(3, s2);
    REQUIRE_FALSE(model.workSites().findSiteOf(3).has_value());
    REQUIRE_THROWS(model.workSites().removeEmployee(3, s2));

    // Promotion
    model.workSites().assignEmployee(4, s1);
    model.employees().promote(4, 3.0);
    REQUIRE(model.getBrigade().getEmployees().find(4)->getType() == "Master");
    REQUIRE(model.workSites().findSiteOf(4) == s1);
    REQUIRE_THROWS(model.employees().promote(4, 2.0)); // Already Master

    // Firing
    model.employees().fire(4);
    REQUIRE(model.getBrigade().getEmployees().find(4) == nullptr);
    REQUIRE_FALSE(model.workSites().findSiteOf(4).has_value());
    REQUIRE_THROWS(model.employees().fire(4));
}

TEST_CASE("Relations service and reader/writer", "[relations]") {
    Model model = createTestModel();
    model.employees().hire(std::make_unique<Worker>(1, "W1", 22, 5));
    model.employees().hire(std::make_unique<Worker>(2, "W2", 23, 5));
    model.employees().hire(std::make_unique<Master>(3, "M1", 35, 2.0));

    // Different brigade parts -> throws
    REQUIRE_THROWS(model.relations().addFriend(1, 3));
    REQUIRE_THROWS(model.relations().addEnemy(1, 3));
    REQUIRE_THROWS(model.relations().addFriend(1, 1));

    // Valid relations
    model.relations().addFriend(1, 2);
    REQUIRE(model.getRelReader().areFriends(1, 2));
    REQUIRE(model.getRelReader().areFriends(2, 1));

    // Switching from friend to enemy overwrites relation
    model.relations().addEnemy(1, 2);
    REQUIRE_FALSE(model.getRelReader().areFriends(1, 2));
    REQUIRE(model.getRelReader().areEnemies(1, 2));

    REQUIRE(model.getRelReader().all("enemy").size() == 1);
    REQUIRE_FALSE(model.getRelReader().knownTypes().empty());

    model.relations().removeEnemy(1, 2);
    REQUIRE_FALSE(model.getRelReader().areEnemies(1, 2));
}

TEST_CASE("Output calculation, penalties, foreman effect and report strategies", "[strategy]") {
    Model model = createTestModel();
    const std::size_t s1 = model.workSites().createWorkSite(100.0);
    const std::size_t s2 = model.workSites().createWorkSite(300.0);

    model.employees().hire(std::make_unique<Foreman>(1, "Boss", 45));
    model.employees().hire(std::make_unique<Master>(2, "M1", 35, 2.0));
    model.employees().hire(std::make_unique<Worker>(3, "W1", 25, 5));
    model.employees().hire(std::make_unique<Worker>(4, "W2", 26, 5));
    model.employees().hire(std::make_unique<Worker>(5, "W3", 27, 5));
    model.employees().hire(std::make_unique<Worker>(6, "W4", 28, 5));

    // Site 1: 3 workers (15) * 1 master (2.0) = 30.0
    model.workSites().assignEmployee(2, s1);
    model.workSites().assignEmployee(3, s1);
    model.workSites().assignEmployee(4, s1);
    model.workSites().assignEmployee(5, s1);

    // Site 2: 1 worker (5) * no master = 5.0
    model.workSites().assignEmployee(6, s2);

    REQUIRE_THAT(model.calculateSiteOutput(s1), WithinRel(30.0));
    REQUIRE_THAT(model.calculateSiteOutput(s2), WithinRel(5.0));
    REQUIRE_THAT(model.calculateReport("total_output"), WithinRel(35.0));
    REQUIRE(model.reports().names().size() == 3);

    // Problem site: s1 takes ceil(100/30)=4 days, s2 takes ceil(300/5)=60 days -> s2 is worst
    REQUIRE(model.findProblemSite() == s2);
    REQUIRE_THAT(model.calculateReport("problem_site"), WithinRel(static_cast<double>(s2)));
    REQUIRE_FALSE(model.areAllTasksCompleted());
    REQUIRE_THAT(model.calculateReport("all_tasks_completed"), WithinRel(0.0));

    // Add friend triple (3, 4, 5) and enemy pair (3, 4)
    model.relations().addFriend(3, 4);
    model.relations().addFriend(3, 5);
    model.relations().addFriend(4, 5);
    model.relations().addEnemy(3, 4); // Replaces friend(3,4) -> 1 enemy pair remains -> penalty = 1.0
    REQUIRE_THAT(model.calculateSiteOutput(s1), WithinRel(29.0));

    // Restore triple (3, 4, 5) and add enemy (5, 6) - worker 6 is on s2, so no enemy pair on s1
    model.relations().addFriend(3, 4);
    model.relations().addEnemy(5, 6);
    REQUIRE_THAT(model.calculateSiteOutput(s1), WithinRel(29.0));

    // Assign Foreman to s1 -> penalties disappear -> back to 30.0
    model.workSites().assignEmployee(1, s1);
    REQUIRE_THAT(model.calculateSiteOutput(s1), WithinRel(30.0));
}

TEST_CASE("Simulation service and StdRandomGenerator", "[simulation]") {
    StdRandomGenerator realRng;
    const std::size_t rVal = realRng.uniformSize(1, 5);
    REQUIRE(rVal >= 1);
    REQUIRE(rVal <= 5);
    const double dVal = realRng.uniformReal(1.0, 2.0);
    REQUIRE(dVal >= 1.0);
    REQUIRE(dVal <= 2.0);

    Model model = createTestModel();
    const std::size_t s1 = model.workSites().createWorkSite(10.0);

    model.employees().hire(std::make_unique<Worker>(1, "W1", 25, 5));
    model.employees().hire(std::make_unique<Worker>(2, "W2", 26, 5));
    model.workSites().assignEmployee(1, s1);
    model.workSites().assignEmployee(2, s1);

    // Output = 10.0, volume = 10.0 -> after 1 day site completes and random relation is added
    model.simulateDay();
    REQUIRE(model.areAllTasksCompleted());
    REQUIRE_FALSE(model.findProblemSite().has_value());
    REQUIRE(model.getRelReader().areFriends(1, 2));
}

TEST_CASE("Serialization, mappers and error handling", "[serialization]") {
    const std::string validFile = "test_brigade_full.json";
    Model model = createTestModel();

    const std::size_t s1 = model.workSites().createWorkSite(150.0);
    model.employees().hire(std::make_unique<Foreman>(1, "Boss", 45));
    model.employees().hire(std::make_unique<Master>(2, "Master", 35, 2.0));
    model.employees().hire(std::make_unique<Worker>(3, "W1", 24, 6));
    model.employees().hire(std::make_unique<Worker>(4, "W2", 28, 4));

    model.workSites().assignEmployee(2, s1);
    model.workSites().assignEmployee(3, s1);
    model.workSites().assignEmployee(4, s1);
    model.relations().addFriend(3, 4);

    REQUIRE(model.save(validFile));

    Model loaded = createTestModel();
    REQUIRE(loaded.load(validFile));
    REQUIRE(loaded.getBrigade().getEmployeeCount() == 4);
    REQUIRE(loaded.getBrigade().isForeman(1));
    REQUIRE(loaded.getRelReader().areFriends(3, 4));
    REQUIRE_THAT(loaded.calculateSiteOutput(s1), WithinRel(20.0));

    // Invalid file paths & corrupted JSON
    REQUIRE_FALSE(loaded.load("non_existent_file_12345.json"));

    {
        std::ofstream badOut(validFile);
        badOut << "{ invalid json content !!!";
    }
    REQUIRE_FALSE(loaded.load(validFile));

    std::remove(validFile.c_str());

    // Direct MapperService edge cases
    MapperService ms;
    ms.registerMapper(std::make_unique<WorkerMapper>());
    REQUIRE(ms.names().size() == 1);
    REQUIRE_THROWS_AS(ms.registerMapper(nullptr), std::invalid_argument);
    REQUIRE_THROWS_AS(ms.getMapper("UnknownType"), std::out_of_range);

    WorkerMapper wm;
    Master m(10, "M", 30, 2.0);
    REQUIRE_THROWS_AS(wm.toDTO(m), std::invalid_argument);
    EmployeeDTO wrongDto{};
    wrongDto.type = "Master";
    REQUIRE_THROWS_AS(wm.fromDTO(wrongDto), std::invalid_argument);
}
