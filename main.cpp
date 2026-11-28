#include <iostream>
#include <memory>
#include <string>
#include <Windows.h>

#include "BaseDevice.hpp"
#include "SmartLamp.hpp"
#include "SmartThermostat.hpp"
#include "IConnectable.hpp"
#include "HeatingModes.hpp"

#include "Watts.hpp"
#include "DeviceSearch.hpp"
#include "PowerMath.hpp"
#include "NetworkGroup.hpp"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    setlocale(LC_ALL, "Russian");

    std::cout << "========== ЛР 6. Статический полиморфизм ==========" << std::endl;

    auto room = std::make_shared<std::string>("Гостиная");

    // Набор устройств для демонстрации
    DeviceList devices;
    devices.push_back(std::make_unique<SmartLamp>("Лампа в коридоре", 10, room));
    devices.push_back(std::make_unique<SmartThermostat>("Термостат кухни", 15, room, std::make_unique<ComfortMode>()));
    devices.push_back(std::make_unique<SmartLamp>("Лампа на кухне", 12, room, 60));

    // 1. Перегрузка функций: Find по названию и по идентификатору
    std::cout << "\n--- 1. Перегрузка функций (Find) ---" << std::endl;
    if (const BaseDevice* found = Find(devices, "Термостат кухни")) {   // версия со строкой
        std::cout << "Найден по названию: " << found->GetName() << std::endl;
    }
    const int firstId = devices[0]->GetId();
    if (const BaseDevice* found = Find(devices, firstId)) {             // версия с числом
        std::cout << "Найден по номеру " << firstId << ": " << found->GetName() << std::endl;
    }
    if (Find(devices, "Несуществующее") == nullptr) {
        std::cout << "Устройство 'Несуществующее' не найдено." << std::endl;
    }

    // 2. Перегрузка операторов: Watts
    std::cout << "\n--- 2. Перегрузка операторов (Watts) ---" << std::endl;
    Watts total;
    int usedWatts = 0;
    for (const auto& device : devices) {
        total += Watts{ device->GetPower() };   // составной оператор +=
        usedWatts += device->GetPower();
    }
    const Watts lampPower{ 10 };
    const Watts thermostatPower{ 15 };
    std::cout << "Суммарная мощность всех устройств: " << total << std::endl;
    std::cout << "Лампа + термостат: " << lampPower + thermostatPower << std::endl;
    std::cout << "3 лампы (Watts * int): " << lampPower * 3 << std::endl;
    std::cout << "3 лампы (int * Watts): " << 3 * lampPower << std::endl;
    std::cout << std::boolalpha; // печатать bool словами, а не 1 и 0
    std::cout << "Лампа слабее термостата (<): " << (lampPower < thermostatPower) << std::endl;
    std::cout << "Лампа == 10 Вт: " << (lampPower == Watts{ 10 }) << std::endl;
    std::cout << "Лампа != 10 Вт: " << (lampPower != Watts{ 10 }) << std::endl;

    // 3. operator<< для иерархии: вывод через ссылку на базовый класс
    std::cout << "\n--- 3. operator<< для иерархии ---" << std::endl;
    for (const auto& device : devices) {
        std::cout << *device << std::endl; // печатается настоящий тип объекта
    }

    // 4. Шаблонная функция с концептом
    std::cout << "\n--- 4. Шаблонная функция (LoadPercent) ---" << std::endl;
    std::cout << "Загрузка сети (int, " << usedWatts << " из 3000 Вт): "
              << LoadPercent(usedWatts, 3000) << "%" << std::endl;
    std::cout << "Загрузка сети (double, 12.5 из 3000.0 Вт): "
              << LoadPercent(12.5, 3000.0) << "%" << std::endl;
    // Недопустимые типы (не компилируются, сообщение компилятора — в отчёте):
    // LoadPercent(std::string{ "450" }, std::string{ "3000" });
    // LoadPercent(Watts{ 450 }, Watts{ 3000 });
    // LoadPercent(450, 3000.0); // разные типы: T выводится и как int, и как double

    // 5. Шаблонный класс NetworkGroup<T>
    std::cout << "\n--- 5. Шаблонный класс (NetworkGroup) ---" << std::endl;
    NetworkGroup<SmartLamp> lamps{ "Лампы" };
    lamps.Add(std::make_unique<SmartLamp>("Лампа 2", 8, room));
    lamps.Add(std::make_unique<SmartLamp>("Лампа 3", 8, room));
    lamps[0].SetBrightness(40);   // lamps[0] — SmartLamp&, методы лампы без приведения типа
    lamps.ConnectAll();

    NetworkGroup<IConnectable> network{ "Домашняя сеть" };
    network.TakeAll(lamps);       // U = SmartLamp: лампа — тоже IConnectable
    std::cout << "В домашней сети: " << network.Size() << ", в группе ламп: " << lamps.Size() << std::endl;
    network.DisconnectAll();
    // Не компилируются:
    // lamps.TakeAll(network);                    // в сети могут быть не только лампы
    // NetworkGroup<SmartThermostat> bad{ "x" };  // термостат не умеет Wi-Fi

    std::cout << "\n========== КОНЕЦ ==========" << std::endl;
    return 0;
}
