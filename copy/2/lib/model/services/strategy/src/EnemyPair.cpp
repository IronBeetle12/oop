#include "EnemyPair.h"
#include <vector>

double EnemyPairCounter::calculate(const Brigade& brigade, const IRelReader& relations) const {
    double total = 0.0;
    for (const auto& [id, site] : brigade.getWorkSites()) {
        total += countForSite(*site, relations);
    }
    return total;
}

double EnemyPairCounter::countForSite(const WorkSite& site, const IRelReader& relations) const {
    const auto& idsSet = site.getEmployeeIds();
    const std::vector<std::size_t> ids(idsSet.begin(), idsSet.end());
    std::size_t pairs = 0;

    for (std::size_t i = 0; i < ids.size(); ++i) {
        for (std::size_t j = i + 1; j < ids.size(); ++j) {
            if (relations.areEnemies(ids[i], ids[j])) {
                ++pairs;
            }
        }
    }
    return static_cast<double>(pairs);
}
