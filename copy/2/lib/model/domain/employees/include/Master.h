#pragma once
#include "BaseEmployee.h"
#include "IQuality.h"
#include "IContribution.h"
#include <memory>

/// @brief Класс мастера с мультипликативным вкладом в выработку.
class Master : public BaseEmployee, public IQuality {
private:
    std::unique_ptr<IContribution> contribution_;
public:
    /// @brief Конструирует мастера.
    /// @param id Уникальный идентификатор.
    /// @param name Имя мастера.
    /// @param age Возраст.
    /// @param mult Мультипликативный коэффициент в диапазоне (1..5].
    /// @throws std::out_of_range Если коэффициент вне диапазона (1..5].
    Master(std::size_t id, std::string name, int age, double mult);
    double getQuality() const override;
    void setQuality(double value) override;
    const IContribution& getContribution() const override;
};
