
#include "Battlemage.h"

#include <iostream>

/** @brief Displays combined warrior and mage statistics. */
void Battlemage::displayInfo() const {
    std::cout << "Боевой маг: " << getName()
              << " | HP: " << getHealth() << "/" << getMaxHealth()
              << " | Физическая атака: " << getAttackPower()
              << " | Магическая атака: " << getMagicPower()
              << " | Мана: " << getMana() << "/" << getMaxMana()
              << '\n';
}

/** @brief Constructs a battlemage with physical and magical abilities. */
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

/** @brief Copy constructor. @param other Battlemage to copy. */
Battlemage::Battlemage(const Battlemage& other)
    : Character(other),
      LivingCharacter(other),
      Warrior(other),
      Mage(other) {
}

/** @brief Assigns both warrior and mage parts. @param other Source battlemage. @return Reference to this object. */
Battlemage& Battlemage::operator=(const Battlemage& other) {
    if (this != &other) {
        Warrior::operator=(other);
        Mage::operator=(other);
    }

    return *this;
}

/** @brief Destructor. */
Battlemage::~Battlemage() = default;

/** @brief Executes the default physical attack. @return Damage dealt. */
int Battlemage::attack() {
    return physicalAttack();
}

/** @brief Executes the inherited warrior attack. @return Physical damage. */
int Battlemage::physicalAttack() {
    return Warrior::attack();
}

/** @brief Executes the inherited mage attack. @return Magical damage. */
int Battlemage::magicalAttack() {
    return Mage::attack();
}
