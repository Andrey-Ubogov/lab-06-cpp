#pragma once
#include <memory>
#include <string_view>
#include <vector>

#include "BaseDevice.hpp"

using DeviceList = std::vector<std::unique_ptr<BaseDevice>>;

// Перегрузка: одно имя, два набора параметров.
// Какую версию вызвать, компилятор решает по типу второго аргумента.

// поиск по названию
inline const BaseDevice* Find(const DeviceList& devices, std::string_view name)
{
    for (const auto& device : devices)
    {
        if (device->GetName() == name)
        {
            return device.get();
        }
    }
    return nullptr;
}

// поиск по идентификатору
inline const BaseDevice* Find(const DeviceList& devices, int id)
{
    for (const auto& device : devices)
    {
        if (device->GetId() == id)
        {
            return device.get();
        }
    }
    return nullptr;
}
