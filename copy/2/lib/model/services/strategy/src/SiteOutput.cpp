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

double SiteOutputCalculator::computeForSite(const Brigade& brigade, const WorkSite& site,
                                            const IRelReader& relations) const {
    double workersSum = 0.0;
    double mastersMult = 1.0;

    for (std::size_t empId : site.getEmployeeIds()) {
        const IEmployee* emp = brigade.getEmployees().find(empId);
        if (!emp) {
            continue;
        }
        if (emp->getType() == "Worker") {
            const auto& q = dynamic_cast<const IQuality&>(*emp);
            workersSum += q.getQuality();
        } else if (emp->getType() == "Master") {
            const auto& q = dynamic_cast<const IQuality&>(*emp);
            mastersMult *= q.getQuality();
        }
    }

    double output = workersSum * mastersMult;

    const std::size_t foremanId = brigade.getForemanId();
    const bool hasForeman = (foremanId != 0 && site.hasEmployee(foremanId));

    if (!hasForeman) {
        const double penalties = enemyCounter_.countForSite(site, relations) +
                                 friendCounter_.countForSite(site, relations);
        output -= penalties;
    }

    return std::max(0.0, output);
}
