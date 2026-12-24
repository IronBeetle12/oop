#pragma once

/// @brief Интерфейс стратегии расчета вклада работника в выработку.
class IContribution {
public:
    virtual ~IContribution() = default;
    /** 
     * @brief Применяет вклад работника к базовому значению выработки.
     * @param base Текущая накопленная выработка на участке.
     * @return Новое значение выработки после применения вклада.
     */
    virtual double apply(double base) const = 0;
    /**
     * @brief Возвращает приоритет применения вклада.
     * @return Приоритет, определяющий порядок вычислений.
     */
    virtual int getPriority() const = 0;
};
