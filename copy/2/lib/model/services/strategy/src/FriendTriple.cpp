#include "FriendTriple.h"
#include <vector>

double FriendTriplesCounter::calculate(const Brigade& brigade, const IRelReader& relations) const {
    double total = 0.0;
    for (const auto& [id, site] : brigade.getWorkSites()) {
        total += countForSite(*site, relations);
    }
    return total;
}

double FriendTriplesCounter::countForSite(const WorkSite& site, const IRelReader& relations) const {
    const auto& idsSet = site.getEmployeeIds();
    const std::vector<std::size_t> ids(idsSet.begin(), idsSet.end());
    std::size_t triples = 0;

    for (std::size_t i = 0; i < ids.size(); ++i) {
        for (std::size_t j = i + 1; j < ids.size(); ++j) {
            if (!relations.areFriends(ids[i], ids[j])) {
                continue;
            }
            for (std::size_t k = j + 1; k < ids.size(); ++k) {
                if (relations.areFriends(ids[i], ids[k]) && relations.areFriends(ids[j], ids[k])) {
                    ++triples;
                }
            }
        }
    }
    return static_cast<double>(triples);
}
