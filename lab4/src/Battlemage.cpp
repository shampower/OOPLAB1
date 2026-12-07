
#include "Battlemage.h"

#include <iostream>

void Battlemage::displayInfo() const {
    std::cout << "Боевой маг: " << getName()
              << " | HP: " << getHealth() << "/" << getMaxHealth()
              << " | Физическая атака: " << getAttackPower()
              << " | Магическая атака: " << getMagicPower()
              << " | Мана: " << getMana() << "/" << getMaxMana()
              << '\n';
}

Battlemage::Battlemage(
    const std::string& name,
    int maxHealth,
    int attackPower,
    int magicPower,
    int maxMana,
    int manaCost
)
    : Character(name),
      LivingCharacter(name, maxHealth),
      Warrior(name, maxHealth, attackPower),
      Mage(name, maxHealth, magicPower, maxMana, manaCost) {
}

Battlemage::Battlemage(const Battlemage& other)
    : Character(other),
      LivingCharacter(other),
      Warrior(other),
      Mage(other) {
}

Battlemage& Battlemage::operator=(const Battlemage& other) {
    if (this != &other) {
        Warrior::operator=(other);
        Mage::operator=(other);
    }

    return *this;
}

Battlemage::~Battlemage() = default;

int Battlemage::attack() {
    return physicalAttack();
}

int Battlemage::physicalAttack() {
    return Warrior::attack();
}

int Battlemage::magicalAttack() {
    return Mage::attack();
}
