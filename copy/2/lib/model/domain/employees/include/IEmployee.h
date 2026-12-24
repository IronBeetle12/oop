#pragma once
#include <cstddef>
#include <string>

/// @brief Базовый интерфейс работника бригады.
class IEmployee {
public:
    virtual ~IEmployee() = default;
    /// @brief Возвращает уникальный идентификатор работника.
    /// @return Уникальный номер работника.
    virtual std::size_t getId() const = 0;
    /// @brief Возвращает имя работника.
    /// @return Константная ссылка на имя.
    virtual const std::string& getName() const = 0;
    /// @brief Возвращает возраст работника.
    /// @return Возраст в годах.
    virtual int getAge() const = 0;
    /// @brief Возвращает строковый идентификатор роли работника.
    /// @return Тип работника ("Worker", "Master", "Foreman").
    virtual const std::string& getType() const = 0;
};
