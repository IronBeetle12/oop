#include "TasksCompleted.h"

double TasksCompletedChecker::calculate(const Brigade& brigade, const IRelReader& /*relations*/) const {
    return allCompleted(brigade) ? 1.0 : 0.0;
}

bool TasksCompletedChecker::allCompleted(const Brigade& brigade) const {
    for (const auto& [id, site] : brigade.getWorkSites()) {
        if (!site->isCompleted()) {
            return false;
        }
    }
    return true;
}
