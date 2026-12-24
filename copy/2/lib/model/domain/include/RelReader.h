#pragma once
#include "IRelReader.h"
#include "Brigade.h"

/// @brief Реализация чтения графа отношений бригады.
class RelReader : public IRelReader {
private:
    const Relations& relations_;
    const std::set<std::string>& knownTypes_;
public:
    /// @brief Конструирует объект чтения отношений.
    /// @param relations Ссылка на словарь отношений.
    /// @param knownTypes Ссылка на множество типов отношений.
    RelReader(const Relations& relations, const std::set<std::string>& knownTypes);
    const std::set<std::size_t>& get(std::size_t id, const std::string& type) const override;
    bool areFriends(std::size_t a, std::size_t b) const override;
    bool areEnemies(std::size_t a, std::size_t b) const override;
    std::vector<std::pair<std::size_t, std::size_t>> all(const std::string& type) const override;
    std::vector<std::string> knownTypes() const override;
};
