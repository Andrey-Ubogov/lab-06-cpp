#pragma once
#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "IConnectable.hpp"

// Группа устройств с Wi-Fi. Группе всё равно, лампы в ней или что-то другое,
// важно только, чтобы устройства умели подключаться к сети (IConnectable).
// Это требование записано концептом std::derived_from.
template <typename T>
requires std::derived_from<T, IConnectable>
class NetworkGroup
{
private:
    std::string m_name{};
    std::vector<std::unique_ptr<T>> m_items{};

public:
    explicit NetworkGroup(std::string_view name)
        : m_name{ name }
    {}

    // ---- обычные методы: им хватает параметра класса T ----

    void Add(std::unique_ptr<T> item)
    {
        m_items.push_back(std::move(item));
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_items.size();
    }

    // at() проверяет границы
    T& operator[](std::size_t index)
    {
        return *m_items.at(index);
    }

    // метод интерфейса IConnectable доступен для любого T
    void ConnectAll()
    {
        for (const auto& item : m_items)
        {
            item->ConnectToWiFi();
        }
    }

    void DisconnectAll()
    {
        for (const auto& item : m_items)
        {
            item->DisconnectFromWiFi();
        }
    }

    // отдать все элементы и остаться пустой
    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_items, {});
    }

    // ---- шаблонный метод: свой параметр U, помимо T ----
    // Принимает группу любого наследника T и забирает её элементы.
    template <typename U>
    requires std::derived_from<U, T>
    void TakeAll(NetworkGroup<U>& other)
    {
        for (auto& item : other.ReleaseAll())
        {
            m_items.push_back(std::move(item));
        }
    }
};
