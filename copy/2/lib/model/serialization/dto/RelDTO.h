#pragma once
#include <cstddef>
#include <string>

/// @brief Структура переноса данных (DTO) для сериализации связи между двумя работниками.
struct RelDTO {
    std::size_t a = 0;     ///< Идентификатор первого работника.
    std::size_t b = 0;     ///< Идентификатор второго работника.
    std::string type;      ///< Тип связи ("friend" или "enemy").
};
