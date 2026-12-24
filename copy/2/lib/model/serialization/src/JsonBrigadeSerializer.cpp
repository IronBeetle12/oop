#include "JsonBrigadeSerializer.h"
#include "RelReader.h"
#include "RelWriter.h"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

void to_json(json& j, const EmployeeDTO& dto) {
    j = json{
        {"type", dto.type},
        {"id", dto.id},
        {"name", dto.name},
        {"age", dto.age},
        {"value", dto.value}
    };
}

void from_json(const json& j, EmployeeDTO& dto) {
    j.at("type").get_to(dto.type);
    j.at("id").get_to(dto.id);
    j.at("name").get_to(dto.name);
    j.at("age").get_to(dto.age);
    j.at("value").get_to(dto.value);
}

void to_json(json& j, const RelDTO& dto) {
    j = json{
        {"a", dto.a},
        {"b", dto.b},
        {"type", dto.type}
    };
}

void from_json(const json& j, RelDTO& dto) {
    j.at("a").get_to(dto.a);
    j.at("b").get_to(dto.b);
    j.at("type").get_to(dto.type);
}

void to_json(json& j, const WorkSiteDTO& dto) {
    j = json{
        {"id", dto.id},
        {"volume", dto.volume},
        {"employeeIds", dto.employeeIds}
    };
}

void from_json(const json& j, WorkSiteDTO& dto) {
    j.at("id").get_to(dto.id);
    j.at("volume").get_to(dto.volume);
    j.at("employeeIds").get_to(dto.employeeIds);
}

void to_json(json& j, const BrigadeDTO& dto) {
    j = json{
        {"foremanId", dto.foremanId},
        {"employees", dto.employees},
        {"relations", dto.relations},
        {"workSites", dto.workSites}
    };
}

void from_json(const json& j, BrigadeDTO& dto) {
    j.at("foremanId").get_to(dto.foremanId);
    j.at("employees").get_to(dto.employees);
    j.at("relations").get_to(dto.relations);
    j.at("workSites").get_to(dto.workSites);
}

JsonBrigadeSerializer::JsonBrigadeSerializer(const MapperService& mapperService,
                                             const IRelMapper& relMapper)
    : mapperService_(mapperService), relMapper_(relMapper) {}

bool JsonBrigadeSerializer::save(const Brigade& brigade, const std::string& path) const {
    try {
        BrigadeDTO dto;
        dto.foremanId = brigade.getForemanId();

        for (const auto& [id, emp] : brigade.getEmployees()) {
            dto.employees.push_back(mapperService_.createDTO(*emp));
        }

        RelReader reader(brigade.relationsData(), brigade.knownTypesData());
        dto.relations = relMapper_.toDTO(reader);

        for (const auto& [id, site] : brigade.getWorkSites()) {
            const auto& idsSet = site->getEmployeeIds();
            dto.workSites.push_back(WorkSiteDTO{
                .id = site->getId(),
                .volume = site->getVolume(),
                .employeeIds = std::vector<std::size_t>(idsSet.begin(), idsSet.end())
            });
        }

        std::ofstream out(path);
        if (!out.is_open()) {
            return false;
        }

        json j = dto;
        out << j.dump(4);
        return out.good();
    } catch (...) {
        return false;
    }
}

std::optional<Brigade> JsonBrigadeSerializer::load(const std::string& path) const {
    try {
        std::ifstream in(path);
        if (!in.is_open()) {
            return std::nullopt;
        }

        json j;
        in >> j;
        const auto dto = j.get<BrigadeDTO>();

        Brigade brigade;
        for (const auto& empDto : dto.employees) {
            brigade.addEmployee(mapperService_.create(empDto));
        }

        if (dto.foremanId != 0) {
            brigade.setForeman(dto.foremanId);
        }

        RelWriter writer(brigade.relationsData(), brigade.knownTypesData());
        relMapper_.fromDTO(dto.relations, writer);

        for (const auto& siteDto : dto.workSites) {
            auto site = std::make_unique<WorkSite>(siteDto.id, siteDto.volume);
            for (std::size_t empId : siteDto.employeeIds) {
                if (brigade.getEmployees().find(empId) != nullptr) {
                    site->addEmployee(empId);
                }
            }
            brigade.addWorkSite(std::move(site));
        }

        return brigade;
    } catch (...) {
        return std::nullopt;
    }
}
