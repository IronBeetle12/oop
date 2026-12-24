#pragma once
#include "BaseEmployee.h"
#include "IQuality.h"
#include "IContribution.h"
#include <memory>

/// @brief Класс рабочего с аддитивным вкладом в выработку.
class Worker : public BaseEmployee, public IQuality {
private:
    std::unique_ptr<IContribution> contribution_;
public:
    /// @brief Конструирует рабочего.
    /// @param id Уникальный идентификатор.
    /// @param name Имя рабочего.
    /// @param age Возраст.
    /// @param additive Аддитивный вклад в диапазоне [1..10].
    /// @throws std::out_of_range Если вклад вне диапазона [1..10].
    Worker(std::size_t id, std::string name, int age, int additive);
    double getQuality() const override;
    void setQuality(double value) override;
    const IContribution& getContribution() const override;
};
