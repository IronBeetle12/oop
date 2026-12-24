#pragma once
#include "IReportStrategy.h"
#include "SiteOutput.h"
#include <optional>

class ProblemSiteFinder : public IReportStrategy {
private:
    SiteOutputCalculator outputCalc_;

public:
    double calculate(const Brigade& brigade, const IRelReader& relations) const override;
    std::optional<std::size_t> find(const Brigade& brigade,
                                    const IRelReader& relations) const;
};
