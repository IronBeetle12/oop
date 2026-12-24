#include "ProblemSite.h"
#include <cmath>
#include <limits>

double ProblemSiteFinder::calculate(const Brigade& brigade, const IRelReader& relations) const {
    auto res = find(brigade, relations);
    return res.has_value() ? static_cast<double>(*res) : -1.0;
}

std::optional<std::size_t> ProblemSiteFinder::find(const Brigade& brigade,
                                                   const IRelReader& relations) const {
    std::optional<std::size_t> worstSiteId;
    double maxDays = -1.0;

    for (const auto& [id, site] : brigade.getWorkSites()) {
        if (site->isCompleted()) {
            continue;
        }

        const double dailyOutput = outputCalc_.computeForSite(brigade, *site, relations);
        const double daysLeft = (dailyOutput <= 1e-9)
                                    ? std::numeric_limits<double>::infinity()
                                    : std::ceil(site->getVolume() / dailyOutput);

        if (!worstSiteId.has_value() || daysLeft > maxDays) {
            maxDays = daysLeft;
            worstSiteId = id;
        }
    }

    return worstSiteId;
}
