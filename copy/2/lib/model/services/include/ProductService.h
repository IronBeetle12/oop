#pragma once
#include "IReportStrategy.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

class ProductService {
private:
    std::map<std::string, std::unique_ptr<IReportStrategy>> strategies_;

public:
    void registerStrategy(std::string name, std::unique_ptr<IReportStrategy> s);
    double run(const std::string& name, const Brigade& b, const IRelReader& r) const;
    std::vector<std::string> names() const;
};
