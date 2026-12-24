#include "SiteOutput.h"
#include "IQuality.h"
#include <algorithm>

double SiteOutputCalculator::calculate(const Brigade& brigade, const IRelReader& relations) const {
    double totalOutput = 0.0;
    for (const auto& [id, site] : brigade.getWorkSites()) {
        totalOutput += computeForSite(brigade, *site, relations);
    }
    return totalOutput;
}

double SiteOutputCalculator::computeForSite(const Brigade& brigade, const WorkSite& site, const IRelReader& relations) const {
    std::vector<const IContribution*> contributions;
    for (std::size_t empId : site.getEmployeeIds()) {
        const IEmployee* emp = brigade.getEmployees().find(empId);
        if (const auto* quality = dynamic_cast<const IQuality*>(emp)) {
            contributions.push_back(&quality->getContribution());
        }
    }
    std::sort(
        contributions.begin(),
        contributions.end(),
        [](const IContribution* a,
           const IContribution* b) {
            return a->getPriority() < b->getPriority();
        }
    );
    double output = 0.0;
    for (const auto* contribution : contributions) {
        output = contribution->apply(output);
    }
    const std::size_t foremanId = brigade.getForemanId();
    const bool hasForeman = foremanId != 0 && site.hasEmployee(foremanId);
    if (!hasForeman) {
        output -= enemyCounter_.countForSite(site, relations);
        output -= friendCounter_.countForSite(site, relations);
    }
    return std::max(0.0, output);
}
