#include "ProductService.h"
#include <stdexcept>
#include <utility>

void ProductService::registerStrategy(std::string name, std::unique_ptr<IReportStrategy> s) {
    if (name.empty()) {
        throw std::invalid_argument("Strategy name cannot be empty");
    }
    if (!s) {
        throw std::invalid_argument("Cannot register null strategy");
    }
    strategies_[std::move(name)] = std::move(s);
}

double ProductService::run(const std::string& name, const Brigade& b, const IRelReader& r) const {
    auto it = strategies_.find(name);
    if (it == strategies_.end()) {
        throw std::out_of_range("Report strategy not found: " + name);
    }
    return it->second->calculate(b, r);
}

std::vector<std::string> ProductService::names() const {
    std::vector<std::string> result;
    result.reserve(strategies_.size());
    for (const auto& [name, _] : strategies_) {
        result.push_back(name);
    }
    return result;
}
