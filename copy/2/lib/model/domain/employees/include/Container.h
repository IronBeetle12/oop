#pragma once
#include "Concepts.h"
#include <memory>
#include <stdexcept>
#include <unordered_map>
#include <utility>

/// @brief Ассоциативный владеющий контейнер для сущностей с уникальным идентификатором.
/// @tparam T Тип хранимой сущности, удовлетворяющий концепту Identifiable.
template <Identifiable T>
class Container {
public:
    using Map = std::unordered_map<std::size_t, std::unique_ptr<T>>;
private:
    Map data_;
public:
    /// @brief Добавляет объект в контейнер.
    /// @param item Умный указатель на добавляемый объект.
    /// @throws std::invalid_argument Если указатель пуст или объект с таким ID уже существует.
    void add(std::unique_ptr<T> item) {
        if (!item) {
            throw std::invalid_argument("Cannot add null item to Container");
        }
        const std::size_t id = item->getId();
        auto [it, inserted] = data_.emplace(id, std::move(item));
        if (!inserted) {
            throw std::invalid_argument("Item with this ID already exists in Container");
        }
    }
    /// @brief Удаляет объект из контейнера по идентификатору.
    /// @param id Идентификатор удаляемого объекта.
    /// @throws std::out_of_range Если объект с указанным ID не найден.
    void remove(std::size_t id) {
        if (data_.erase(id) == 0) {
            throw std::out_of_range("Item with given ID not found in Container");
        }
    }
    /// @brief Ищет объект по идентификатору.
    /// @param id Идентификатор объекта.
    /// @return Указатель на объект или nullptr, если объект не найден.
    T* find(std::size_t id) {
        auto it = data_.find(id);
        return (it != data_.end()) ? it->second.get() : nullptr;
    }
    /// @brief Ищет объект по идентификатору (константная версия).
    /// @param id Идентификатор объекта.
    /// @return Константный указатель на объект или nullptr.
    const T* find(std::size_t id) const {
        auto it = data_.find(id);
        return (it != data_.end()) ? it->second.get() : nullptr;
    }
    /// @brief Возвращает внутреннее отображение всех элементов.
    /// @return Константная ссылка на таблицу элементов.
    const Map& items() const {
        return data_;
    }
    /// @brief Возвращает количество элементов в контейнере.
    /// @return Число хранимых объектов.
    std::size_t size() const {
        return data_.size();
    }
    /// @brief Возвращает итератор на начало контейнера.
    auto begin() { return data_.begin(); }
    /// @brief Возвращает итератор на конец контейнера.
    auto end() { return data_.end(); }
    /// @brief Возвращает константный итератор на начало контейнера.
    auto begin() const { return data_.begin(); }
    /// @brief Возвращает константный итератор на конец контейнера.
    auto end() const { return data_.end(); }
    /**
     * @brief Заменяет элемент контейнера другим 
     * элементом с таким же идентификатором.
     * @param item - новый элемент
     * @throws std::invalid_argument - пустой указатель.
     * @throws std::out_of_range - элемент не найден.
     */
    void replace(std::unique_ptr<T> item) {
        if (!item) {
            throw std::invalid_argument("Null item");
        }
        auto it = data_.find(item->getId());
        if (it == data_.end()) {
            throw std::out_of_range("Item not found");
        }
        it->second = std::move(item);
    }
};
