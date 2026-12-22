#pragma once
#include <compare>
#include <iostream>
#include <span>

// Мощность в ваттах. Значимый класс: ведёт себя как число (складывается,
// умножается, сравнивается), поэтому для него есть арифметические операторы.
class Watts
{
private:
    long long m_value{ 0 };

public:
    Watts() = default;

    // explicit: Watts w = 10; не скомпилируется, число само не станет мощностью
    explicit Watts(long long value)
        : m_value{ value }
    {}

    // составные операторы — методы: меняют сам объект
    Watts& operator+=(Watts other)
    {
        m_value += other.m_value;
        return *this;
    }

    Watts& operator*=(int count)
    {
        m_value *= count;
        return *this;
    }

    // обычные бинарные операторы — свободные функции, выражены через составные
    friend Watts operator+(Watts left, Watts right)
    {
        left += right;
        return left;
    }

    friend Watts operator*(Watts power, int count)
    {
        power *= count;
        return power;
    }

    // чтобы работало и 3 * power
    friend Watts operator*(int count, Watts power)
    {
        return power * count;
    }

    // все шесть сравнений: ==, !=, <, <=, >, >=
    auto operator<=>(const Watts&) const = default;

    // вывод в поток: левый операнд — std::ostream, поэтому это не метод,
    // а friend (ему нужно закрытое поле m_value)
    friend std::ostream& operator<<(std::ostream& out, Watts power)
    {
        return out << power.m_value << " Вт";
    }
};

// свободная функция: сумма мощностей из любого непрерывного диапазона
inline Watts TotalPower(std::span<const Watts> amounts)
{
    Watts sum{};
    for (const Watts w : amounts) sum += w;
    return sum;
}