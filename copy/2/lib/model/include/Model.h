#pragma once
#include "Brigade.h"
#include "BrigadeService.h"
#include "IBrigadeSerializer.h"
#include "IRandomGenerator.h"
#include "ProductService.h"
#include "RelReader.h"
#include "RelService.h"
#include "RelWriter.h"
#include "SimulationService.h"
#include "WorksiteService.h"
#include <cstddef>
#include <memory>
#include <optional>
#include <string>

class Model {
private:
    Brigade brigade_;
    RelReader relReader_;
    RelWriter relWriter_;
    std::unique_ptr<IRandomGenerator> rng_;

    BrigadeService brigadeService_;
    WorkSiteService workSiteService_;
    RelService relService_;
    ProductService productService_;
    SimulationService simulationService_;
    std::unique_ptr<IBrigadeSerializer<Brigade>> serializer_;

public:
    Model(std::unique_ptr<IRandomGenerator> rng,
          std::unique_ptr<IBrigadeSerializer<Brigade>> serializer);

    const Brigade& getBrigade() const;
    const IRelReader& getRelReader() const;

    BrigadeService& employees();
    WorkSiteService& workSites();
    RelService& relations();
    ProductService& reports();
    const ProductService& reports() const;

    void simulateDay();
    double calculateReport(const std::string& reportName) const;
    double calculateSiteOutput(std::size_t siteId) const;
    std::optional<std::size_t> findProblemSite() const;
    bool areAllTasksCompleted() const;

    bool save(const std::string& filePath) const;
    bool load(const std::string& filePath);
};
