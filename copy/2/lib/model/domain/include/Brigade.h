#pragma once
#include "Container.h"
#include "WorkSite.h"
#include "IEmployee.h"
#include <map>
#include <memory>
#include <set>
#include <string>

using Relations = std::map<std::size_t, std::map<std::string, std::set<std::size_t>>>;

/// @brief Агрегат бригады, хранящий таблицу работников, участки работ и граф межличностных связей.
class Brigade {
private:
    std::size_t id_{0};
    Container<IEmployee> employees_;
    Container<WorkSite> workSites_;
    Relations relations_;
    std::set<std::string> knownTypes_;
    std::size_t foremanId_{0};

public:
    /// @brief Возвращает идентификатор бригады.
    std::size_t getId() const;
    /// @brief Возвращает общее количество работников в бригаде.
    std::size_t getEmployeeCount() const;
    /// @brief Проверяет, является ли работник с заданным ID бригадиром.
    /// @param id Идентификатор работника.
    bool isForeman(std::size_t id) const;
    /// @brief Назначает бригадира по идентификатору существующего работника.
    /// @param id Идентификатор работника (0 — сброс бригадира).
    /// @throws std::out_of_range Если работник не найден в бригаде.
    void setForeman(std::size_t id);
    /// @brief Возвращает ID текущего бригадира (0, если не назначен).
    std::size_t getForemanId() const;
    /// @brief Возвращает константный контейнер работников.
    const Container<IEmployee>& getEmployees() const;
    /// @brief Возвращает изменяемый контейнер работников.
    Container<IEmployee>& getEmployees();
    /// @brief Возвращает константный контейнер участков работ.
    const Container<WorkSite>& getWorkSites() const;
    /// @brief Возвращает изменяемый контейнер участков работ.
    Container<WorkSite>& getWorkSites();
    /// @brief Возвращает изменяемую структуру связей.
    Relations& relationsData();
    /// @brief Возвращает константную структуру связей.
    const Relations& relationsData() const;
    /// @brief Возвращает изменяемое множество зарегистрированных типов связей.
    std::set<std::string>& knownTypesData();
    /// @brief Возвращает константное множество зарегистрированных типов связей.
    const std::set<std::string>& knownTypesData() const;
    /// @brief Добавляет нового работника в бригаду.
    /// @param e Умный указатель на работника.
    /// @throws std::logic_error Если пытаются добавить второго бригадира.
    void addEmployee(std::unique_ptr<IEmployee> e);
    /// @brief Увольняет работника, удаляя его со всех участков и из графа связей.
    /// @param id Идентификатор работника.
    void removeEmployee(std::size_t id);
    /// @brief Добавляет новый участок работ в бригаду.
    /// @param w Умный указатель на участок.
    void addWorkSite(std::unique_ptr<WorkSite> w);
    /// @brief Удаляет участок работ по идентификатору.
    /// @param id Идентификатор участка.
    void removeWorkSite(std::size_t id);
};
