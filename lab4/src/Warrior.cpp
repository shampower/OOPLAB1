#include "Warrior.h"

#include <algorithm>

#include <iostream>

/** @brief Displays warrior statistics. */
void Warrior::displayInfo() const {
    std::cout << "Воин: " << getName()
              << " | HP: " << getHealth() << "/" << getMaxHealth()
              << " | Сила атаки: " << getAttackPower() << '\n';
}

/** @brief Constructs a warrior. @param name Character name. @param maxHealth Maximum health. @param attackPower Physical attack power. */
Warrior::Warrior(const std::string& name, int maxHealth, int attackPower)
    : Character(name),
      LivingCharacter(name, maxHealth),
      attackPower_(std::max(0, attackPower)) {
}

/** @brief Copy constructor. @param other Warrior to copy. */
Warrior::Warrior(const Warrior& other)
    : Character(other),
      LivingCharacter(other),
      attackPower_(other.attackPower_) {
}

/** @brief Assigns another warrior state. @param other Source warrior. @return Reference to this object. */
Warrior& Warrior::operator=(const Warrior& other) {
    if (this != &other) {
        LivingCharacter::operator=(other);
        attackPower_ = other.attackPower_;
    }

    return *this;
}

/** @brief Destructor. */
Warrior::~Warrior() = default;

/** @brief Performs a physical attack if the warrior is alive. @return Damage dealt. */
int Warrior::attack() {
    if (!isAlive()) {
        return 0;
    }

    recordDamage(attackPower_);
    return attackPower_;
}

/** @brief Returns physical attack power. @return Attack power. */
int Warrior::getAttackPower() const {
    return attackPower_;
}