#pragma once
#include <cstddef>
#include <string>

/// @brief Структура переноса данных (DTO) для сериализации работника.
struct EmployeeDTO {
    std::string type;      ///< Тип работника ("Worker", "Master", "Foreman").
    std::size_t id = 0;    ///< Уникальный идентификатор работника.
    std::string name;      ///< Имя работника.
    int age = 0;           ///< Возраст работника.
    double value = 0.0;    ///< Показатель качества (аддитивный или мультипликативный вклад).
};
