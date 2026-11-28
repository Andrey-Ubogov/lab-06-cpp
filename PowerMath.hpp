#pragma once
#include <concepts>
#include <stdexcept>

// Концепт: тип — целое или число с плавающей точкой.
// Всё, что не число (строка, Watts, указатель), шаблон не примет.
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// Загрузка электросети в процентах: сколько Вт потребляют устройства
// от допустимой мощности сети. Оба аргумента одного типа T.
template <Numeric T>
[[nodiscard]] double LoadPercent(T used, T capacity)
{
    if (capacity == 0)
    {
        throw std::invalid_argument{ "LoadPercent: capacity == 0" };
    }
    return 100.0 * static_cast<double>(used) / static_cast<double>(capacity);
}
