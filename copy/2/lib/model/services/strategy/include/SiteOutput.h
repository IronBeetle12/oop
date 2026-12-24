#pragma once
#include "IReportStrategy.h"
#include "EnemyPair.h"
#include "FriendTriple.h"

class SiteOutputCalculator : public IReportStrategy {
private:
    EnemyPairCounter enemyCounter_;
    FriendTriplesCounter friendCounter_;

public:
    double calculate(const Brigade& brigade, const IRelReader& relations) const override;
    double computeForSite(const Brigade& brigade, const WorkSite& site,
                          const IRelReader& relations) const;
};
