#pragma once
#include <variant>
#include <string>
#include <iostream>
#include "Watts.hpp"

struct CashPayment { Watts amount{}; };
struct CardPayment { Watts amount{}; std::string lastDigits{}; };
struct DebtWaiver { std::string reason{}; };

using Payment = std::variant<CashPayment, CardPayment, DebtWaiver>;

// Обобщённая лямбда для visit (пункт 7)
inline void ProcessPayment(const Payment& p)
{
    std::visit([](const auto& value) {
        using T = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<T, CashPayment>)
            std::cout << "  Наличными: " << value.amount << "\n";
        else if constexpr (std::is_same_v<T, CardPayment>)
            std::cout << "  Картой *" << value.lastDigits << ": " << value.amount << "\n";
        else
            std::cout << "  Списано: " << value.reason << "\n";
        }, p);
}