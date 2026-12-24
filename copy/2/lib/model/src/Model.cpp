#include "Model.h"
#include "ProblemSite.h"
#include "SiteOutput.h"
#include "TasksCompleted.h"
#include <stdexcept>
#include <utility>

Model::Model(std::unique_ptr<IRandomGenerator> rng,
             std::unique_ptr<IBrigadeSerializer<Brigade>> serializer)
    : relReader_(brigade_.relationsData(), brigade_.knownTypesData()),
      relWriter_(brigade_.relationsData(), brigade_.knownTypesData()),
      rng_(std::move(rng)),
      brigadeService_(brigade_, relWriter_),
      workSiteService_(brigade_),
      relService_(brigade_, relWriter_),
      simulationService_(brigade_, *rng_, relReader_, relWriter_),
      serializer_(std::move(serializer)) {
    if (!rng_ || !serializer_) {
        throw std::invalid_argument("Model dependencies cannot be null");
    }

    productService_.registerStrategy("total_output", std::make_unique<SiteOutputCalculator>());
    productService_.registerStrategy("all_tasks_completed", std::make_unique<TasksCompletedChecker>());
    productService_.registerStrategy("problem_site", std::make_unique<ProblemSiteFinder>());
}

const Brigade& Model::getBrigade() const {
    return brigade_;
}

const IRelReader& Model::getRelReader() const {
    return relReader_;
}

BrigadeService& Model::employees() {
    return brigadeService_;
}

WorkSiteService& Model::workSites() {
    return workSiteService_;
}

RelService& Model::relations() {
    return relService_;
}

ProductService& Model::reports() {
    return productService_;
}

const ProductService& Model::reports() const {
    return productService_;
}

void Model::simulateDay() {
    simulationService_.simulateDay();
}

double Model::calculateReport(const std::string& reportName) const {
    return productService_.run(reportName, brigade_, relReader_);
}

double Model::calculateSiteOutput(std::size_t siteId) const {
    const WorkSite* site = brigade_.getWorkSites().find(siteId);
    if (!site) {
        throw std::out_of_range("Work site #" + std::to_string(siteId) + " not found");
    }
    SiteOutputCalculator calc;
    return calc.computeForSite(brigade_, *site, relReader_);
}

std::optional<std::size_t> Model::findProblemSite() const {
    ProblemSiteFinder finder;
    return finder.find(brigade_, relReader_);
}

bool Model::areAllTasksCompleted() const {
    TasksCompletedChecker checker;
    return checker.allCompleted(brigade_);
}

bool Model::save(const std::string& filePath) const {
    return serializer_->save(brigade_, filePath);
}

bool Model::load(const std::string& filePath) {
    auto loaded = serializer_->load(filePath);
    if (!loaded.has_value()) {
        return false;
    }
    brigade_ = std::move(*loaded);
    return true;
}
