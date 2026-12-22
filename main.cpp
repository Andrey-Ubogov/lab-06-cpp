#include <iostream>
#include <memory>
#include <string>
#include <Windows.h>
#include <span>
#include <array>
#include <map>

#include "BaseDevice.hpp"
#include "SmartLamp.hpp"
#include "SmartThermostat.hpp"
#include "IConnectable.hpp"
#include "HeatingModes.hpp"

#include "Watts.hpp"
#include "DeviceSearch.hpp"
#include "PowerMath.hpp"
#include "NetworkGroup.hpp"

#include "DeviceAlgorithms.hpp"
#include "Payment.hpp"
#include "FineCalculator.hpp"
#include "DeviceRegistry.hpp"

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

    // 6. Алгоритмы (ЛР 7)
    std::cout << "\n--- 6. Алгоритмы (ЛР 7) ---\n";

    devices[0]->TurnOn();
    devices[1]->TurnOn();

    if (auto* p = FindFirstOverPower(devices, 11))
        std::cout << "Первое >11 Вт: " << p->GetName() << "\n";
    std::cout << "Самое мощное: " << MostPowerful(devices)->GetName() << "\n";

    SortByPowerDesc(devices);
    std::cout << "После сортировки по мощности (убыв.):\n";
    for (const auto& d : devices) std::cout << "  " << d->GetName() << " (" << d->GetPower() << " Вт)\n";

    auto onNames = OnDeviceNames(devices);   // views — лениво
    std::cout << "Включённые устройства (ленивый views):\n";
    for (auto name : onNames) std::cout << "  " << name << "\n";

    auto onDevices = CollectOnDevices(devices);
    std::cout << "Включённых устройств (transfer): " << onDevices.size() << "\n";
    for (const auto* d : onDevices) std::cout << "  " << d->GetName() << "\n";

    devices[2]->Break();          // сломать третье

    std::cout << "Есть сломанные? " << std::boolalpha << HasBroken(devices) << "\n";
    RemoveBroken(devices);
    std::cout << "После удаления сломанных: " << devices.size() << " устройств\n";

    auto powers = CollectPowers(devices);
    std::cout << "Сумма мощностей (через transform): "
        << TotalPower(powers) << "\n";

    // 7. std::variant
    std::cout << "\n--- 7. std::variant ---\n";
    std::vector<Payment> payments{
        CashPayment{ Watts{ 120 } },
        CardPayment{ Watts{ 400 }, "4421" },
        DebtWaiver{ "сотрудник" },
    };
    for (const auto& p : payments) ProcessPayment(p);

    // 8. std::function в поле
    std::cout << "\n--- 8. std::function в поле ---\n";
    FineCalculator calc{ [](int days) { return Watts{ 10 } *days; } };
    std::cout << "Штраф (10 ед/день, 12 дней): " << calc.FineFor(12) << "\n";
    calc.SetPolicy([](int days) { return Watts{ 5 } *days; });
    std::cout << "Штраф (5 ед/день, 12 дней): " << calc.FineFor(12) << "\n";

    // 9. Захват по значению и по ссылке
    std::cout << "\n--- 9. Захват переменных ---\n";
    int limit = 10;
    auto byValue = [limit](int power) { return power > limit; };
    auto byRef = [&limit](int power) { return power > limit; };
    limit = 30;
    std::cout << "byValue(25) = " << byValue(25) << " (limit был 10)\n";
    std::cout << "byRef(25)   = " << byRef(25) << " (limit стал 30)\n";

    // 10. [this] в методе класса
    std::cout << "\n--- 10. Захват [this] ---\n";
    DeviceRegistry reg;
    reg.Add(std::make_unique<SmartLamp>("Лампа рег.", 10, room));
    reg.Add(std::make_unique<SmartThermostat>("Термостат рег.", 15, room, std::make_unique<ComfortMode>()));
    std::cout << "Мощных (>20) при пороге 20: " << reg.CountPowerful() << "\n";
    reg.SetPowerLimit(12);
    std::cout << "Мощных (>12) при пороге 12: " << reg.CountPowerful() << "\n";

    // 11. std::span: одна функция для array, vector и их части ---
    std::cout << "\n--- 11. std::span ---\n";

    // array фиксированного размера — тариф по категориям
    const std::array<Watts, 3> tariff{ Watts{10}, Watts{15}, Watts{20} };
    std::cout << "Тариф (array): " << TotalPower(tariff) << "\n";

    // vector мощностей, полученный через transform (см. блок 6)
    const std::vector<Watts> allPowers = CollectPowers(devices);
    std::cout << "Все мощности (vector): " << TotalPower(allPowers) << "\n";

    // span на первые 2 элемента вектора — без копирования
    std::cout << "Первые 2 мощности: "
        << TotalPower(std::span{ allPowers }.first(2)) << "\n";

    // блок 12. std::list — очередь на обслуживание
    std::cout << "\n--- 12. std::list ---\n";
    std::list<std::string> serviceQueue{ "Лампа в коридоре", "Термостат кухни", "Лампа на кухне" };
    serviceQueue.push_back("Новое устройство");
    serviceQueue.insert(std::next(serviceQueue.begin()), "Срочное устройство");
    for (const auto& name : serviceQueue) std::cout << "  " << name << "\n";
    std::erase(serviceQueue, "Термостат кухни");
    std::cout << "Осталось в очереди: " << serviceQueue.size() << "\n";

    // блок 13. std::map — потребление по имени устройства
    std::cout << "\n--- 13. std::map ---\n";
    std::map<std::string, Watts> powerByName;
    for (const auto& d : devices)
        powerByName[d->GetName()] += Watts{ d->GetPower() };
    for (const auto& [name, power] : powerByName)
        std::cout << "  " << name << ": " << power << "\n";
    std::cout << "Есть 'Термостат кухни'? " << powerByName.contains("Термостат кухни") << "\n";

    std::cout << "\n========== КОНЕЦ ==========" << std::endl;
    return 0;
}
