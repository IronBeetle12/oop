#pragma once
#include "IEmployeeMapper.h"

/// @brief Маппер для преобразования объектов класса Foreman в EmployeeDTO и обратно.
class ForemanMapper : public IEmployeeMapper {
public:
    /// @brief Возвращает строковый тип "Foreman".
    /// @return Константная ссылка на строку "Foreman".
    const std::string& getType() const override;
    /// @brief Преобразует объект Foreman в DTO.
    /// @param e Ссылка на объект работника (должен иметь тип Foreman).
    /// @return Заполненная структура EmployeeDTO.
    /// @throws std::invalid_argument Если передан работник другого типа.
    EmployeeDTO toDTO(const IEmployee& e) const override;
    /// @brief Создает экземпляр Foreman из DTO.
    /// @param d Структура EmployeeDTO.
    /// @return Умный указатель на созданный объект Foreman.
    /// @throws std::invalid_argument Если тип в DTO не равен "Foreman".
    std::unique_ptr<IEmployee> fromDTO(const EmployeeDTO& d) const override;
};
