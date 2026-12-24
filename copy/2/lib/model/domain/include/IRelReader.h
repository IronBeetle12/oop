#pragma once
#include <cstddef>
#include <set>
#include <string>
#include <utility>
#include <vector>

/// @brief Интерфейс чтения межличностных отношений между работниками.
class IRelReader {
public:
    virtual ~IRelReader() = default;
    /// @brief Возвращает множество ID работников, связанных с данным работником указанным типом связи.
    /// @param id Идентификатор работника.
    /// @param type Тип связи ("friend" или "enemy").
    virtual const std::set<std::size_t>& get(std::size_t id, const std::string& type) const = 0;
    /// @brief Проверяет, являются ли два работника друзьями.
    virtual bool areFriends(std::size_t a, std::size_t b) const = 0;
    /// @brief Проверяет, являются ли два работника врагами.
    virtual bool areEnemies(std::size_t a, std::size_t b) const = 0;
    /// @brief Возвращает все уникальные пары работников с заданным типом связи.
    /// @param type Тип связи.
    virtual std::vector<std::pair<std::size_t, std::size_t>> all(const std::string& type) const = 0;
    /// @brief Возвращает список всех известных типов связей.
    virtual std::vector<std::string> knownTypes() const = 0;
};
