#include "RelMapper.h"

std::vector<RelDTO> RelMapper::toDTO(const IRelReader& reader) const {
    std::vector<RelDTO> result;
    for (const std::string& type : reader.knownTypes()) {
        for (const auto& [a, b] : reader.all(type)) {
            result.push_back(RelDTO{.a = a, .b = b, .type = type});
        }
    }
    return result;
}

void RelMapper::fromDTO(const std::vector<RelDTO>& data, IRelWriter& writer) const {
    for (const auto& rel : data) {
        writer.add(rel.a, rel.b, rel.type);
    }
}
