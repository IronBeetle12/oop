#pragma once
#include "Brigade.h"
#include "IBrigadeSerializer.h"
#include "IRelMapper.h"
#include "MapperService.h"
#include <string>

class JsonBrigadeSerializer : public IBrigadeSerializer<Brigade> {
private:
    const MapperService& mapperService_;
    const IRelMapper& relMapper_;
public:
    JsonBrigadeSerializer(const MapperService& mapperService, const IRelMapper& relMapper);

    bool save(const Brigade& brigade, const std::string& path) const override;
    std::optional<Brigade> load(const std::string& path) const override;
};
