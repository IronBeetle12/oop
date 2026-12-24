#pragma once
#include "IEmployeeMapper.h"

/// @brief Маппер для преобразования объектов класса Worker в EmployeeDTO и обратно.
class WorkerMapper : public IEmployeeMapper {
public:
    /// @brief Возвращает строковый тип "Worker".
    /// @return Константная ссылка на строку "Worker".
    const std::string& getType() const override;
    /// @brief Преобразует объект Worker в DTO.
    /// @param e Ссылка на объект работника (должен иметь тип Worker).
    /// @return Заполненная структура EmployeeDTO.
    /// @throws std::invalid_argument Если передан работник другого типа.
    EmployeeDTO toDTO(const IEmployee& e) const override;
    /// @brief Создает экземпляр Worker из DTO.
    /// @param d Структура EmployeeDTO.
    /// @return Умный указатель на созданный объект Worker.
    /// @throws std::invalid_argument Если тип в DTO не равен "Worker".
    std::unique_ptr<IEmployee> fromDTO(const EmployeeDTO& d) const override;
};
