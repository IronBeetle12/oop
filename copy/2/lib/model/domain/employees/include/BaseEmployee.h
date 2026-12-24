#pragma once
#include "IEmployee.h"

/// @brief Абстрактный базовый класс работника с общими атрибутами.
class BaseEmployee : public IEmployee {
protected:
    std::size_t id_;
    std::string name_;
    int age_;
    std::string type_;
public:
    /// @brief Конструирует базового работника.
    /// @param id Уникальный идентификатор.
    /// @param name Имя работника.
    /// @param age Возраст работника (от 18 до 100 лет).
    /// @param type Наименование должности.
    /// @throws std::invalid_argument Если имя или тип пустые.
    /// @throws std::out_of_range Если возраст выходит за пределы [18..100].
    BaseEmployee(std::size_t id, std::string name, int age, std::string type);
    std::size_t getId() const override;
    const std::string& getName() const override;
    int getAge() const override;
    const std::string& getType() const override;
};
