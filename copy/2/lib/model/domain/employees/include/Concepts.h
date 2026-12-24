#pragma once
#include <concepts>
#include <cstddef>
#include <string>

/// @brief Концепт сущностей, обладающих уникальным числовым идентификатором.
template <typename T>
concept Identifiable = requires(const T t) {
    { t.getId() } -> std::convertible_to<std::size_t>;
};

/// @brief Концепт сущностей, обладающих строковым именем.
template <typename T>
concept Named = requires(const T t) {
    { t.getName() } -> std::convertible_to<std::string>;
};

/// @brief Концепт именованной идентифицируемой сущности.
template <typename T>
concept Entity = Identifiable<T> && Named<T>;

/// @brief Концепт агрегата бригады для использования в шаблонных сериализаторах.
template <typename T>
concept BrigadeLike = Identifiable<T> && requires(const T t, std::size_t id) {
    { t.getEmployeeCount() } -> std::convertible_to<std::size_t>;
    { t.isForeman(id) } -> std::convertible_to<bool>;
    { t.getEmployees() };
    { t.getWorkSites() };
};
