#pragma once
#include "Concepts.h"
#include "BrigadeDTO.h"
#include <optional>
#include <string>

template <BrigadeLike B>
class IBrigadeSerializer {
public:
    virtual ~IBrigadeSerializer() = default;

    virtual bool save(const B& brigade, const std::string& path) const = 0;
    virtual std::optional<B> load(const std::string& path) const = 0;
};
