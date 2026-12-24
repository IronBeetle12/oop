#include "SimulationService.h"
#include "SiteOutput.h"
#include <utility>
#include <vector>

SimulationService::SimulationService(Brigade& brigade, IRandomGenerator& rng,
                                     IRelReader& reader, IRelWriter& writer)
    : brigade_(brigade), rng_(rng), reader_(reader), writer_(writer) {}

void SimulationService::simulateDay() {
    SiteOutputCalculator calculator;
    for (auto& [siteId, site] : brigade_.getWorkSites()) {
        const double dailyOutput = calculator.computeForSite(brigade_, *site, reader_);
        site->applyProgress(dailyOutput);
        const auto& empIdsSet = site->getEmployeeIds();
        const std::vector<std::size_t> empIds(empIdsSet.begin(), empIdsSet.end());
        std::vector<std::pair<std::size_t, std::size_t>> friendCandidates;
        std::vector<std::pair<std::size_t, std::size_t>> enemyCandidates;
        for (std::size_t i = 0; i < empIds.size(); ++i) {
            const IEmployee* empA = brigade_.getEmployees().find(empIds[i]);
            if (!empA) {
                continue;
            }
            for (std::size_t j = i + 1; j < empIds.size(); ++j) {
                const IEmployee* empB = brigade_.getEmployees().find(empIds[j]);
                if (!empB || empA->getType() != empB->getType()) {
                    continue;
                }
                const std::size_t a = empIds[i];
                const std::size_t b = empIds[j];

                if (!reader_.areFriends(a, b) && !reader_.areEnemies(a, b)) {
                    friendCandidates.emplace_back(a, b);
                    enemyCandidates.emplace_back(a, b);
                }
            }
        }
        if (!friendCandidates.empty()) {
            const std::size_t idx = rng_.uniformSize(0, friendCandidates.size() - 1);
            const auto [a, b] = friendCandidates[idx];
            writer_.add(a, b, "friend");
            std::erase_if(enemyCandidates, [a, b](const auto& p) {
                return (p.first == a && p.second == b) || (p.first == b && p.second == a);
            });
        }
        if (!enemyCandidates.empty()) {
            const std::size_t idx = rng_.uniformSize(0, enemyCandidates.size() - 1);
            const auto [a, b] = enemyCandidates[idx];
            writer_.add(a, b, "enemy");
        }
    }
}
