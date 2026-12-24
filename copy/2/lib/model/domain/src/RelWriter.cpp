#include "RelWriter.h"
#include <stdexcept>

RelWriter::RelWriter(Relations& relations, std::set<std::string>& knownTypes)
    : relations_(relations), knownTypes_(knownTypes) {}

void RelWriter::add(std::size_t a, std::size_t b, const std::string& type) {
    if (a == b) {
        throw std::invalid_argument("Employee cannot have a relation with themselves");
    }
    if (type.empty()) {
        throw std::invalid_argument("Relation type cannot be empty");
    }
    knownTypes_.insert(type);
    relations_[a][type].insert(b);
    relations_[b][type].insert(a);
}

void RelWriter::remove(std::size_t a, std::size_t b, const std::string& type) {
    if (auto itA = relations_.find(a); itA != relations_.end()) {
        if (auto itType = itA->second.find(type); itType != itA->second.end()) {
            itType->second.erase(b);
        }
    }
    if (auto itB = relations_.find(b); itB != relations_.end()) {
        if (auto itType = itB->second.find(type); itType != itB->second.end()) {
            itType->second.erase(a);
        }
    }
}

void RelWriter::removeAll(std::size_t id) {
    relations_.erase(id);
    for (auto& [empId, typesMap] : relations_) {
        for (auto& [type, peers] : typesMap) {
            peers.erase(id);
        }
    }
}

void RelWriter::registerType(const std::string& type) {
    if (type.empty()) {
        throw std::invalid_argument("Relation type cannot be empty");
    }
    knownTypes_.insert(type);
}
