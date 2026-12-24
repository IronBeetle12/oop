#include "RelReader.h"

RelReader::RelReader(const Relations& relations, const std::set<std::string>& knownTypes)
    : relations_(relations), knownTypes_(knownTypes) {}

const std::set<std::size_t>& RelReader::get(std::size_t id, const std::string& type) const {
    static const std::set<std::size_t> kEmptySet;
    auto empIt = relations_.find(id);
    if (empIt == relations_.end()) {
        return kEmptySet;
    }
    auto typeIt = empIt->second.find(type);
    if (typeIt == empIt->second.end()) {
        return kEmptySet;
    }
    return typeIt->second;
}

bool RelReader::areFriends(std::size_t a, std::size_t b) const {
    return get(a, "friend").contains(b);
}

bool RelReader::areEnemies(std::size_t a, std::size_t b) const {
    return get(a, "enemy").contains(b);
}

std::vector<std::pair<std::size_t, std::size_t>> RelReader::all(const std::string& type) const {
    std::vector<std::pair<std::size_t, std::size_t>> result;
    for (const auto& [id, typesMap] : relations_) {
        auto typeIt = typesMap.find(type);
        if (typeIt != typesMap.end()) {
            for (std::size_t peerId : typeIt->second) {
                if (id < peerId) {
                    result.emplace_back(id, peerId);
                }
            }
        }
    }
    return result;
}

std::vector<std::string> RelReader::knownTypes() const {
    return {knownTypes_.begin(), knownTypes_.end()};
}
