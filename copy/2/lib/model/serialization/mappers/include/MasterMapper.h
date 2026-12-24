#pragma once
#include "IEmployeeMapper.h"

/// @brief Маппер для преобразования объектов класса Master в EmployeeDTO и обратно.
class MasterMapper : public IEmployeeMapper {
public:
    /// @brief Возвращает строковый тип "Master".
    /// @return Константная ссылка на строку "Master".
    const std::string& getType() const override;
    /// @brief Преобразует объект Master в DTO.
    /// @param e Ссылка на объект работника (должен иметь тип Master).
    /// @return Заполненная структура EmployeeDTO.
    /// @throws std::invalid_argument Если передан работник другого типа.
    EmployeeDTO toDTO(const IEmployee& e) const override;
    /// @brief Создает экземпляр Master из DTO.
    /// @param d Структура EmployeeDTO.
    /// @return Умный указатель на созданный объект Master.
    /// @throws std::invalid_argument Если тип в DTO не равен "Master".
    std::unique_ptr<IEmployee> fromDTO(const EmployeeDTO& d) const override;
};
