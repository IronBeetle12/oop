#pragma once
#include "Brigade.h"
#include "IRelReader.h"

class IReportStrategy {
public:
    virtual ~IReportStrategy() = default;

    virtual double calculate(const Brigade& brigade, const IRelReader& relations) const = 0;
};
