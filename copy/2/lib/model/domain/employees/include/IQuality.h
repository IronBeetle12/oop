#pragma once
#include "IContribution.h"

/// @brief Интерфейс сущностей, обладающих изменяемым показателем качества работы.
class IQuality {
public:
    virtual ~IQuality() = default;
    /// @brief Возвращает текущее значение качества работы.
    /// @return Показатель качества.
    virtual double getQuality() const = 0;
    /// @brief Устанавливает новое значение качества работы.
    /// @param value Новое значение качества.
    /// @throws std::invalid_argument Если формат числа некорректен для данной роли.
    /// @throws std::out_of_range Если значение выходит за допустимый диапазон.
    virtual void setQuality(double value) = 0;
    /**
     * @brief Возвращает стратегию вклада работника.
     * @return Константная ссылка на стратегию.
     */
    virtual const IContribution& getContribution() const = 0;
};
