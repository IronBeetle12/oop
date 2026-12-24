#pragma once
#include "IReportStrategy.h"

class FriendTriplesCounter : public IReportStrategy {
public:
    double calculate(const Brigade& brigade, const IRelReader& relations) const override;
    double countForSite(const WorkSite& site, const IRelReader& relations) const;
};
