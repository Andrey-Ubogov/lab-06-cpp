# Лабораторная работа №7. Контейнеры, алгоритмы и лямбда-функции

## Часть 1. C++ (STL: контейнеры, алгоритмы, views, variant, лямбды, std::function)

## Тема проекта
**Симулятор умного дома.** Работа продолжает ЛР 6: иерархия `BaseDevice` →
`SmartLamp`, `SmartThermostat`, интерфейс `IConnectable` и значимый класс
`Watts` остаются без изменений. Здесь хранение объектов переведено на
стандартные контейнеры, ручные циклы заменены алгоритмами, а поведение
передаётся лямбда-функциями.

---

## Что добавлено

### 1. Контейнеры

| Контейнер | Что хранит | Почему выбран |
|---|---|---|
| `std::array<Watts, 3>` | тариф по категориям устройств | размер известен при компиляции, доступ по номеру O(1) |
| `std::vector<std::unique_ptr<BaseDevice>>` | весь фонд устройств (`DeviceList`) | доступ по номеру и `push_back` в конец — O(1); выбор по умолчанию |
| `std::list<std::string>` | очередь устройств на обслуживание | частые вставка/удаление в середине, ссылки на элементы не «съезжают» |
| `std::map<std::string, Watts>` | потребление по имени устройства | поиск/вставка по ключу O(log n), обход по порядку ключей |
| `std::span<const Watts>` | параметр функции `TotalPower` | принимает и `array`, и `vector`, и их часть, ничего не копирует |

Объекты базового и производного классов хранятся в `DeviceList` как
`std::unique_ptr<BaseDevice>`: вектор владеет объектами, обращение — через
`->` (виртуальный `Describe()`), `new`/`delete` не используются.

### 2. Алгоритмы — `DeviceAlgorithms.hpp`

| Алгоритм | Что делает в проекте |
|---|---|
| `std::ranges::find_if` | `FindFirstOverPower` — первое устройство мощнее порога; `FindByName` — поиск по имени (заменяет ручной цикл из `DeviceSearch.hpp`) |
| `std::ranges::max_element` | `MostPowerful` — самое мощное устройство (с проекцией `&BaseDevice::GetPower`) |
| `std::ranges::transform` | `CollectOnDevices` — подборка включённых устройств (аналог `copy_if`); `CollectPowers` — мощности всех устройств в `vector<Watts>` |
| `std::erase_if` | `RemoveBroken` — удаление сломанных устройств (`remove_if` + `erase` одной функцией) |
| `std::ranges::sort` | `SortByPowerDesc` — сортировка по мощности по убыванию |
| `std::ranges::any_of` | `HasBroken` — есть ли сломанные устройства |
| `std::views::filter` | `OnDeviceNames` — ленивый фильтр включённых устройств |
| `std::views::transform` | `OnDeviceNames` — ленивое преобразование к имени |

`CollectOnDevices` реализован через `transform` + `std::erase(result, nullptr)`,
а не через `copy_if`: `std::unique_ptr` не копируется, поэтому `copy_if` не
может писать элемент `const unique_ptr<BaseDevice>&` в `vector<const BaseDevice*>`.

### 3. `std::variant` — `Payment.hpp`

```cpp
struct CashPayment { Watts amount{}; };
struct CardPayment { Watts amount{}; std::string lastDigits{}; };
struct DebtWaiver  { std::string reason{}; };
using Payment = std::variant<CashPayment, CardPayment, DebtWaiver>;
```

Обработка — `std::visit` с обобщённой лямбдой (`auto` + `if constexpr`).
Если забыть обработать вариант, программа не скомпилируется.

### 4. Лямбда-функции

Условия поиска, фильтрации, удаления, правила сравнения при сортировке и
преобразования передаются в алгоритмы лямбдами (см. `DeviceAlgorithms.hpp`).

### 5. Захват переменных

- по значению `[limit]` — копия на момент создания лямбды;
- по ссылке `[&limit]` — лямбда видит текущее значение;
- `[this]` в методе класса `DeviceRegistry::CountPowerful` — доступ к полю
  `m_powerLimit` через указатель на объект.

Вывод: `byValue(25) = true` (limit был 10), `byRef(25) = false` (limit стал 30).

### 6. `std::function` в поле — `FineCalculator.hpp`

```cpp
class FineCalculator {
private:
    std::function<Watts(int)> m_policy{};
public:
    explicit FineCalculator(std::function<Watts(int)> policy);
    void SetPolicy(std::function<Watts(int)> policy);
    [[nodiscard]] Watts FineFor(int days) const { return m_policy(days); }
};
```

Правило штрафа хранится в поле `std::function<Watts(int)> m_policy` и
задаётся лямбдой. Поведение заменяется методом `SetPolicy`:

- 10 ед/день → 120 Вт за 12 дней;
- 5 ед/день → 60 Вт за 12 дней.

По сравнению с объектом поведения `IHeatingMode` из ЛР 5: новое правило —
новая лямбда (проще), но нет имени правила в коде и на диаграмме классов,
и неудобно, если у правила несколько связанных операций.

### 7. Обобщённая лямбда

`ProcessPayment` в `Payment.hpp` — лямбда с параметром `auto`, вызывается
для трёх разных типов из `std::variant` через `std::visit`.

---

## Структура проекта

| Файл | Назначение |
|---|---|
| `main.cpp` | демонстрация всех пунктов ЛР 6 и ЛР 7 |
| `BaseDevice.hpp/.cpp` | базовый класс (+ `operator<<` для иерархии) |
| `SmartLamp.hpp/.cpp`, `SmartThermostat.hpp/.cpp` | наследники |
| `IConnectable.hpp`, `IHeatingMode.hpp`, `HeatingModes.hpp` | интерфейсы и режимы |
| `Watts.hpp` | значимый класс с операторами + `TotalPower(std::span<const Watts>)` |
| `DeviceSearch.hpp` | перегруженные `Find` (ЛР 6) |
| `PowerMath.hpp` | концепт `Numeric` и шаблон `LoadPercent` (ЛР 6) |
| `NetworkGroup.hpp` | шаблонный класс (ЛР 6) |
| `DeviceAlgorithms.hpp` | алгоритмы и views ЛР 7 |
| `Payment.hpp` | `std::variant` + `std::visit` + обобщённая лямбда |
| `FineCalculator.hpp` | `std::function` в поле |
| `DeviceRegistry.hpp` | захват `[this]` в методе класса |

Шаблоны функций и классов целиком находятся в заголовочных файлах.

---

## Сборка и запуск

Стандарт — **C++20**. Программа использует `Windows.h` (кодировка консоли),
поэтому собирается под Windows.

### Visual Studio
1. Открыть `lab-06-cpp.vcxproj` (проект переиспользуется).
2. **Свойства проекта → C/C++ → Язык → Стандарт языка C++** — `ISO C++20 (/std:c++20)`.
3. Собрать (`Ctrl+Shift+B`) и запустить (`Ctrl+F5`).

### Командная строка MSVC
```
cl /std:c++20 /EHsc /utf-8 main.cpp BaseDevice.cpp SmartLamp.cpp SmartThermostat.cpp
main.exe
```

### Командная строка GCC (MinGW)
```
g++ -std=c++20 -Wall -Wextra -o lab-07 main.cpp BaseDevice.cpp SmartLamp.cpp SmartThermostat.cpp
lab-07.exe
```