#pragma once
#include "IContribution.h"

/// @brief Мультипликативный вклад мастера в дневную выработку.
class Multi : public IContribution {
private:
    double multiplier_;
public:
    /** 
     * @brief Конструирует мультипликативный вклад.
     * @param multiplier Коэффициент вклада в полуинтервале (1..5].
     * @throws std::out_of_range Если значение выходит за пределы (1..5].
     */
    explicit Multi(double multiplier);
    /** 
     * @brief Умножает текущую выработку на коэффициент мастера.
     * @param base Текущая выработка.
     * @return Произведение базовой выработки и коэффициента.
     */
    double apply(double base) const override;
    int getPriority() const override;
};
