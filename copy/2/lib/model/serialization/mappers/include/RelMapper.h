#pragma once
#include "IRelMapper.h"

/// @brief Маппер для преобразования графа межличностных отношений в список RelDTO и обратно.
class RelMapper : public IRelMapper {
public:
    /// @brief Извлекает все уникальные отношения из IRelReader в вектор DTO.
    /// @param reader Интерфейс чтения отношений.
    /// @return Вектор структур RelDTO.
    std::vector<RelDTO> toDTO(const IRelReader& reader) const override;
    /// @brief Загружает отношения из вектора DTO в IRelWriter.
    /// @param data Вектор структур RelDTO.
    /// @param writer Интерфейс записи отношений.
    void fromDTO(const std::vector<RelDTO>& data, IRelWriter& writer) const override;
};
