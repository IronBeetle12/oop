#include "RelService.h"
#include <stdexcept>

RelService::RelService(Brigade& brigade, IRelWriter& writer)
    : brigade_(brigade), writer_(writer) {}

void RelService::validate(std::size_t a, std::size_t b) const {
    if (a == b) {
        throw std::invalid_argument("Cannot create relation with oneself");
    }
    const IEmployee* empA = brigade_.getEmployees().find(a);
    const IEmployee* empB = brigade_.getEmployees().find(b);
    if (!empA || !empB) {
        throw std::out_of_range("One or both employees not found in brigade");
    }

    if (empA->getType() != empB->getType()) {
        throw std::logic_error("Employees must belong to the same part of the brigade");
    }
}

void RelService::addFriend(std::size_t a, std::size_t b) {
    validate(a, b);
    writer_.remove(a, b, "enemy");
    writer_.add(a, b, "friend");
}

void RelService::addEnemy(std::size_t a, std::size_t b) {
    validate(a, b);
    writer_.remove(a, b, "friend");
    writer_.add(a, b, "enemy");
}

void RelService::removeFriend(std::size_t a, std::size_t b) {
    writer_.remove(a, b, "friend");
}

void RelService::removeEnemy(std::size_t a, std::size_t b) {
    writer_.remove(a, b, "enemy");
}

void RelService::removeAll(std::size_t id) {
    writer_.removeAll(id);
}
