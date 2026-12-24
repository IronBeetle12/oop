#pragma once
#include "EmployeeDTO.h"
#include "RelDTO.h"
#include "WorkSiteDTO.h"
#include <cstddef>
#include <vector>

/// @brief Корневая структура переноса данных (DTO) для сериализации всего состояния бригады.
struct BrigadeDTO {
    std::vector<EmployeeDTO> employees;   ///< Список всех работников бригады.
    std::vector<RelDTO> relations;        ///< Список всех связей между работниками.
    std::vector<WorkSiteDTO> workSites;   ///< Список всех участков работ.
    std::size_t foremanId = 0;            ///< Идентификатор текущего бригадира (0, если не назначен).
};
