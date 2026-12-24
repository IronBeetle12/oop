#pragma once
#include "IReportStrategy.h"

class TasksCompletedChecker : public IReportStrategy {
public:
    double calculate(const Brigade& brigade, const IRelReader& relations) const override;
    bool allCompleted(const Brigade& brigade) const;
};
