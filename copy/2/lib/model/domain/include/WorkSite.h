#pragma once
#include <cstddef>
#include <set>

/// @brief Представляет участок работ с требуемым объемом и составом назначенных работников.
class WorkSite {
private:
    std::size_t id_;
    double volume_;
    std::set<std::size_t> employeeIds_;
public:
    /// @brief Конструирует участок работ.
    /// @param id Уникальный номер участка.
    /// @param volume Требуемый объем работ (неотрицательный).
    /// @throws std::invalid_argument Если объем отрицателен или некорректен.
    WorkSite(std::size_t id, double volume);
    /// @brief Возвращает номер участка.
    std::size_t getId() const;
    /// @brief Возвращает оставшийся объем работ.
    double getVolume() const;
    /// @brief Устанавливает новый объем работ на участке.
    /// @param volume Новое значение объема.
    /// @throws std::invalid_argument Если объем отрицателен.
    void setVolume(double volume);
    /// @brief Возвращает множество ID работников на участке.
    const std::set<std::size_t>& getEmployeeIds() const;
    /// @brief Проверяет, назначен ли указанный работник на данный участок.
    /// @param id Идентификатор работника.
    /// @return true, если работник присутствует на участке.
    bool hasEmployee(std::size_t id) const;
    /// @brief Добавляет работника на участок.
    /// @param id Идентификатор работника.
    void addEmployee(std::size_t id);
    /// @brief Снимает работника с участка.
    /// @param id Идентификатор работника.
    void removeEmployee(std::size_t id);
    /// @brief Уменьшает оставшийся объем работ на величину дневной выработки.
    /// @param amount Величина выполненной работы.
    /// @throws std::invalid_argument Если величина отрицательна.
    void applyProgress(double amount);
    /// @brief Проверяет, завершены ли все работы на участке.
    /// @return true, если остаток объема равен нулю.
    bool isCompleted() const;
};
