#include <iostream>
#include <string>
#include <fcntl.h>
#include <io.h>

// Перечисление типов оружия
enum class WeaponType {
    ONEHANDED,
    TWOHANDED,
    BOW,
    CROSSBOW
};

// Базовый класс оружия — теперь абстрактный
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

    virtual int getDamage() const { return damage; }

    // 1. Чисто виртуальная функция — делает класс абстрактным
    virtual void Attack() const = 0;

    virtual ~Weapon() {}

    bool operator>(const Weapon& other) const {
        return this->getDamage() > other.getDamage();
    }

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

    int getDamage() const override {
        return Weapon::getDamage() + extraDamage;
    }

    // 2. Реализация чисто виртуальной функции
    void Attack() const override {
        std::wcout << L"Атакуем магическим оружием" << std::endl;
    }
};

// 5. Дочерний класс — одноразовое оружие
class OneTimeWeapon : public Weapon {
private:
    // 6. Флаг использования
    mutable bool used;

public:
    OneTimeWeapon() : Weapon(), used(false) {}

    OneTimeWeapon(const std::string& name, int damage, WeaponType type)
        : Weapon(name, damage, type), used(false) {
    }

    // 7. Реализация Attack с логикой одноразовости
    void Attack() const override {
        if (used) {
            std::wcout << L"Оружие уже было использовано" << std::endl;
        }
        else {
            std::wcout << L"Атакуем одноразовым оружием" << std::endl;
            used = true;  // mutable позволяет менять поле из const-метода
        }
    }

    bool isUsed() const { return used; }
};

// 9. Шаблон класса — хранение оружия в двух руках
template <typename LeftType, typename RightType>
class DualWield {
private:
    LeftType leftHand;
    RightType rightHand;

public:
    // 10. Конструктор
    DualWield(const LeftType& left, const RightType& right)
        : leftHand(left), rightHand(right) {
    }

    // 10. GET-методы
    LeftType getLeft() const { return leftHand; }
    RightType getRight() const { return rightHand; }

    // 10. SET-методы
    void setLeft(const LeftType& left) { leftHand = left; }
    void setRight(const RightType& right) { rightHand = right; }
};

int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);

    // 3. Попытка создать экземпляр абстрактного класса — раскомментируй,
    //    и компилятор выдаст ошибку:
    // Weapon w;  // error: cannot declare variable 'w' to be of abstract type 'Weapon'

    // 4. Создаём экземпляр магического оружия и вызываем Attack
    std::wcout << L"--- Магическое оружие ---" << std::endl;
    MagicWeapon staff("Посох огня", 30, WeaponType::TWOHANDED, 15);
    staff.Attack();

    // 8. Одноразовое оружие — дважды вызываем Attack
    std::wcout << L"\n--- Одноразовое оружие ---" << std::endl;
    OneTimeWeapon bomb("Бомба", 50, WeaponType::ONEHANDED);
    bomb.Attack();  // первый раз — атакуем
    bomb.Attack();  // второй раз — уже использовано

    // 11. Тест шаблона: типы оружия + целый тип (id)
    std::wcout << L"\n--- Шаблон DualWield ---" << std::endl;

    // Вариант 1: два разных типа оружия
    DualWield<MagicWeapon, OneTimeWeapon> dual(staff, bomb);
    std::wcout << L"Левая рука — " << dual.getLeft().getName().c_str()
        << L", урон: " << dual.getLeft().getDamage() << std::endl;
    std::wcout << L"Правая рука — " << dual.getRight().getName().c_str()
        << L", урон: " << dual.getRight().getDamage() << std::endl;

    // Вариант 2: оружие + целый тип (id из БД)
    DualWield<MagicWeapon, int> mixed(staff, 42);
    std::wcout << L"\nОружие + ID:" << std::endl;
    std::wcout << L"Левая рука — " << mixed.getLeft().getName().c_str()
        << L", урон: " << mixed.getLeft().getDamage() << std::endl;
    std::wcout << L"ID в правой руке: " << mixed.getRight() << std::endl;

    // Проверка SET-метода
    mixed.setRight(777);
    std::wcout << L"ID после setRight: " << mixed.getRight() << std::endl;

    // Вариант 3: два целых типа
    DualWield<int, int> ids(10, 20);
    std::wcout << L"\nДва ID: левый = " << ids.getLeft()
        << L", правый = " << ids.getRight() << std::endl;

    return 0;
}