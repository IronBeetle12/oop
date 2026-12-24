#pragma once
#include "IReportStrategy.h"

class EnemyPairCounter : public IReportStrategy {
public:
    double calculate(const Brigade& brigade, const IRelReader& relations) const override;
    double countForSite(const WorkSite& site, const IRelReader& relations) const;
};
