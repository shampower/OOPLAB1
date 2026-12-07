
#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include "Export.h"
class Character;
RPG_API void showCharacterStats(const Character& character);

class RPG_API Character {
private:
    std::string name_;
    int damageDealt_;

    static int totalDamageDealt_;
    static int topDamage_;
    static std::string topDamageDealerName_;

protected:
    // Учитывает нанесённый персонажем урон
    void recordDamage(int damage);

friend RPG_API void showCharacterStats(const Character& character);
public:
    // Конструктор
    explicit Character(const std::string& name);

    // Конструктор копирования
    Character(const Character& other);

    // Оператор присваивания
    Character& operator=(const Character& other);

    // Виртуальный деструктор
    virtual ~Character();

    // Чисто виртуальные методы
    virtual void displayInfo() const = 0;
    virtual int attack() = 0;
    virtual void takeDamage(int damage) = 0;
    virtual bool isAlive() const = 0;

    // Получение информации
    const std::string& getName() const;
    int getDamageDealt() const;

    // Статические методы
    static int getTotalDamageDealt();
    static std::string getTopDamageDealer();
};

#endif
