#pragma once
#include <cstddef>
#include <vector>

/// @brief Структура переноса данных (DTO) для сериализации участка работ.
struct WorkSiteDTO {
    std::size_t id = 0;                     ///< Номер участка работ.
    double volume = 0.0;                    ///< Оставшийся объем работ.
    std::vector<std::size_t> employeeIds;   ///< Список ID работников, назначенных на участок.
};
