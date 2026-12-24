#pragma once
#include <cstddef>
#include <string>

/// @brief Интерфейс модификации межличностных отношений между работниками.
class IRelWriter {
public:
    virtual ~IRelWriter() = default;
    /// @brief Добавляет симметричную связь между двумя работниками.
    /// @param a ID первого работника.
    /// @param b ID второго работника.
    /// @param type Тип связи.
    virtual void add(std::size_t a, std::size_t b, const std::string& type) = 0;
    /// @brief Удаляет симметричную связь между двумя работниками.
    virtual void remove(std::size_t a, std::size_t b, const std::string& type) = 0;
    /// @brief Удаляет все связи указанного работника.
    /// @param id Идентификатор работника.
    virtual void removeAll(std::size_t id) = 0;
    /// @brief Регистрирует новый тип связи в системе.
    /// @param type Наименование типа связи.
    virtual void registerType(const std::string& type) = 0;
};
