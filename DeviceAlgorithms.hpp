#pragma once
#include <algorithm>
#include <ranges>
#include <vector>
#include <string_view>
#include <memory>
#include "BaseDevice.hpp"
#include "Watts.hpp"

using DeviceList = std::vector<std::unique_ptr<BaseDevice>>;

// find_if: первое устройство с мощностью больше порога
inline const BaseDevice* FindFirstOverPower(const DeviceList& devices, int limit)
{
    auto it = std::ranges::find_if(devices, [limit](const auto& d) {
        return d->GetPower() > limit;
        });
    return it != devices.end() ? it->get() : nullptr;
}

// find: по имени (заменяет ручной цикл из DeviceSearch.hpp)
inline const BaseDevice* FindByName(const DeviceList& devices, std::string_view name)
{
    auto it = std::ranges::find_if(devices, [name](const auto& d) {
        return d->GetName() == name;
        });
    return it != devices.end() ? it->get() : nullptr;
}

// min/max_element: самое мощное и самое слабое устройство
inline const BaseDevice* MostPowerful(const DeviceList& devices)
{
    auto it = std::ranges::max_element(devices, {}, &BaseDevice::GetPower);
    return it != devices.end() ? it->get() : nullptr;
}

// через transform + erase(nullptr): подборка включённых устройств 
inline std::vector<const BaseDevice*> CollectOnDevices(const DeviceList& devices)
{
    std::vector<const BaseDevice*> result;
    std::ranges::transform(devices, std::back_inserter(result),
        [](const auto& d) -> const BaseDevice* {
            return d->GetIsOn() ? d.get() : nullptr;
        });
    std::erase(result, nullptr);   // убрать nullptr
    return result;
}

// remove_if + erase: убрать сломанные устройства
inline void RemoveBroken(DeviceList& devices)
{
    std::erase_if(devices, [](const auto& d) { return d->GetIsBroken(); });
}

// sort: по мощности (по убыванию)
inline void SortByPowerDesc(DeviceList& devices)
{
    std::ranges::sort(devices, [](const auto& a, const auto& b) {
        return a->GetPower() > b->GetPower();
        });
}

// any_of: есть ли сломанные
inline bool HasBroken(const DeviceList& devices)
{
    return std::ranges::any_of(devices,
        [](const auto& d) { return d->GetIsBroken(); });
}

// transform: мощности всех устройств в вектор
inline std::vector<Watts> CollectPowers(const DeviceList& devices)
{
    std::vector<Watts> powers;
    std::ranges::transform(devices, std::back_inserter(powers),
        [](const auto& d) { return Watts{ d->GetPower() }; });
    return powers;
}

// views::filter + views::transform: имена включённых устройств (лениво)
inline auto OnDeviceNames(const DeviceList& devices)
{
    return devices
        | std::views::filter([](const auto& d) { return d->GetIsOn(); })
        | std::views::transform([](const auto& d) { return d->GetName(); });
}