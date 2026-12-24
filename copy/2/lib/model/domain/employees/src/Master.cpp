#include "Master.h"
#include "IContribution.h"
#include "Multi.h"
#include <utility>

Master::Master(std::size_t id, std::string name, int age, double mult)
    : BaseEmployee(id, std::move(name), age, "Master"),
      contribution_(std::make_unique<Multi>(mult)) {}

double Master::getQuality() const {
    return contribution_->apply(1.0);
}

void Master::setQuality(double value) {
    contribution_ = std::make_unique<Multi>(value);
}

const IContribution& Master::getContribution() const {
    return *contribution_;
}
