#pragma once
#include "BaseEmployee.h"

/// @brief Класс бригадира, поддерживающего дисциплину на участке без прямого вклада в выработку.
class Foreman : public BaseEmployee {
public:
    /// @brief Конструирует бригадира.
    /// @param id Уникальный идентификатор.
    /// @param name Имя бригадира.
    /// @param age Возраст.
    Foreman(std::size_t id, std::string name, int age);
};
