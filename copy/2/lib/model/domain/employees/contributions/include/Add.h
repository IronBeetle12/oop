#pragma once
#include "IContribution.h"

/// @brief Аддитивный вклад рабочего в дневную выработку.
class Add : public IContribution {
private:
    int additive_;
public:
    /** 
     * @brief Конструирует аддитивный вклад.
     * @param additive Целочисленное значение вклада в диапазоне [1..10].
     * @throws std::out_of_range Если значение выходит за пределы [1..10].
     */
    explicit Add(int additive);
    /** @brief Прибавляет вклад рабочего к текущей выработке.
     * @param base Текущая выработка.
     * @return Сумма базовой выработки и вклада.
     */
    double apply(double base) const override;
    int getPriority() const override;
};
