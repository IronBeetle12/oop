#pragma once
#include "IRelReader.h"
#include "IRelWriter.h"
#include "RelDTO.h"
#include <vector>

class IRelMapper {
public:
    virtual ~IRelMapper() = default;

    virtual std::vector<RelDTO> toDTO(const IRelReader& reader) const = 0;
    virtual void fromDTO(const std::vector<RelDTO>& data, IRelWriter& writer) const = 0;
};
