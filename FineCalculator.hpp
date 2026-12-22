#pragma once
#include <functional>
#include "Watts.hpp"

class FineCalculator {
private:
    std::function<Watts(int)> m_policy{};
public:
    explicit FineCalculator(std::function<Watts(int)> policy)
        : m_policy{ std::move(policy) } {
    }

    void SetPolicy(std::function<Watts(int)> policy) { m_policy = std::move(policy); }
    [[nodiscard]] Watts FineFor(int days) const { return m_policy(days); }
};