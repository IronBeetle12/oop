#pragma once
#include "IRelWriter.h"
#include "Brigade.h"

/// @brief Реализация записи в граф отношений бригады.
class RelWriter : public IRelWriter {
private:
    Relations& relations_;
    std::set<std::string>& knownTypes_;
public:
    /// @brief Конструирует объект записи отношений.
    RelWriter(Relations& relations, std::set<std::string>& knownTypes);
    void add(std::size_t a, std::size_t b, const std::string& type) override;
    void remove(std::size_t a, std::size_t b, const std::string& type) override;
    void removeAll(std::size_t id) override;
    void registerType(const std::string& type) override;
};
