#pragma once
#include <algorithm>
#include <vector>
#include <memory>
#include "BaseDevice.hpp"

class DeviceRegistry {
private:
    int m_powerLimit{ 20 };   // порог Ђмощногої устройства
    std::vector<std::unique_ptr<BaseDevice>> m_devices{};
public:
    void Add(std::unique_ptr<BaseDevice> d) { m_devices.push_back(std::move(d)); }

    // [this] Ч л€мбда видит актуальное m_powerLimit
    [[nodiscard]] long long CountPowerful() const {
        return std::ranges::count_if(m_devices, [this](const auto& d) {
            return d->GetPower() > m_powerLimit;
            });
    }
    void SetPowerLimit(int v) { m_powerLimit = v; }
};