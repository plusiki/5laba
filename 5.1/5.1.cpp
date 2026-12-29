#include <iostream>
#include <string>
#include <fcntl.h>
#include <io.h>

// 1. Перечисление типов оружия
enum class WeaponType {
    ONEHANDED,
    TWOHANDED,
    BOW,
    CROSSBOW
};

// Базовый класс оружия
class Weapon {
private:
    std::string name;
    int damage;
    WeaponType type;

public:
    Weapon() : name("Без имени"), damage(0), type(WeaponType::ONEHANDED) {}

    Weapon(const std::string& name, int damage, WeaponType type)
        : name(name), damage(damage), type(type) {
    }

    std::string getName() const { return name; }
    WeaponType getType() const { return type; }

    // 1. Виртуальный метод урона
    virtual int getDamage() const { return damage; }

    // Виртуальный деструктор — хорошая практика при наследовании
    virtual ~Weapon() {}

    // 4. Перегрузка оператора > — сравниваем по урону через getDamage()
    bool operator>(const Weapon& other) const {
        return this->getDamage() > other.getDamage();
    }

    // 4. Перегрузка оператора < — тоже по урону через getDamage()
    bool operator<(const Weapon& other) const {
        return this->getDamage() < other.getDamage();
    }
};

// Дочерний класс — магическое оружие
class MagicWeapon : public Weapon {
private:
    int extraDamage;

public:
    MagicWeapon() : Weapon(), extraDamage(0) {}

    MagicWeapon(const std::string& name, int damage, WeaponType type, int extraDamage)
        : Weapon(name, damage, type), extraDamage(extraDamage) {
    }

    int getExtraDamage() const { return extraDamage; }

    // 2. Переопределяем виртуальный метод — сумма базового и доп. урона
    int getDamage() const override {
        return Weapon::getDamage() + extraDamage;
    }
};

int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);

    // 3. Проверка: магическое оружие возвращает сумму урона
    Weapon sword("Меч", 25, WeaponType::ONEHANDED);
    MagicWeapon staff("Посох огня", 30, WeaponType::TWOHANDED, 15);

    std::wcout << L"Урон меча:         " << sword.getDamage() << std::endl;
    std::wcout << L"Урон посоха огня:  " << staff.getDamage()
        << L" (30 базовый + 15 доп.)" << std::endl;

    // Проверка полиморфизма через указатель базового класса
    Weapon* polyPtr = &staff;
    std::wcout << L"Через указатель Weapon*: " << polyPtr->getDamage() << std::endl;

    // 5. Проверка операторов > и <
    std::wcout << L"\n--- Сравнение оружия ---" << std::endl;

    // Меч (25) vs Посох (45) — посох сильнее
    if (sword < staff) {
        std::wcout << L"Меч < Посох огня (25 < 45) — верно" << std::endl;
    }
    if (staff > sword) {
        std::wcout << L"Посох огня > Меч (45 > 25) — верно" << std::endl;
    }

    // Два магических оружия: 30+15=45 vs 20+5=25
    MagicWeapon iceStaff("Посох льда", 20, WeaponType::TWOHANDED, 5);
    std::wcout << L"\nУрон посоха льда:  " << iceStaff.getDamage()
        << L" (20 базовый + 5 доп.)" << std::endl;

    if (staff > iceStaff) {
        std::wcout << L"Посох огня > Посох льда (45 > 25) — верно" << std::endl;
    }
    if (iceStaff < staff) {
        std::wcout << L"Посох льда < Посох огня (25 < 45) — верно" << std::endl;
    }

    // Обычное оружие vs обычное оружие: Меч (25) vs Лук (18)
    Weapon bow("Лук", 18, WeaponType::BOW);
    if (sword > bow) {
        std::wcout << L"\nМеч > Лук (25 > 18) — верно" << std::endl;
    }

    return 0;
}