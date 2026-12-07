
#include "LivingCharacter.h"

#include <algorithm>

#include <iostream>

/** @brief Displays the character health information. */
void LivingCharacter::displayInfo() const {
    std::cout << "Персонаж: " << getName()
              << " | Здоровье: " << getHealth()
              << "/" << getMaxHealth() << '\n';
}

/** @brief Constructs a living character and initializes its health. @param name Character name. @param maxHealth Maximum health. */
LivingCharacter::LivingCharacter(const std::string& name, int maxHealth)
    : Character(name),
      health_(std::max(1, maxHealth)),
      maxHealth_(std::max(1, maxHealth)) {
}

/** @brief Copy constructor. @param other Character to copy. */
LivingCharacter::LivingCharacter(const LivingCharacter& other)
    : Character(other),
      health_(other.health_),
      maxHealth_(other.maxHealth_) {
}

/** @brief Copies the state of another living character. @param other Source character. @return Reference to this object. */
LivingCharacter& LivingCharacter::operator=(const LivingCharacter& other) {
    if (this != &other) {
        Character::operator=(other);
        health_ = other.health_;
        maxHealth_ = other.maxHealth_;
    }

    return *this;
}

/** @brief Virtual destructor. */
LivingCharacter::~LivingCharacter() = default;

/** @brief Applies damage and prevents health from falling below zero. @param damage Incoming damage. */
void LivingCharacter::takeDamage(int damage) {
    if (damage <= 0 || !isAlive()) {
        return;
    }

    health_ = std::max(0, health_ - damage);
}

/** @brief Checks whether the character is alive. @return True if health is greater than zero. */
bool LivingCharacter::isAlive() const {
    return health_ > 0;
}

/** @brief Returns current health. @return Current health value. */
int LivingCharacter::getHealth() const {
    return health_;
}

/** @brief Returns maximum health. @return Maximum health value. */
int LivingCharacter::getMaxHealth() const {
    return maxHealth_;
}

/** @brief Restores health without exceeding the maximum. @param amount Amount of health to restore. */
void LivingCharacter::heal(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }

    health_ = std::min(maxHealth_, health_ + amount);
}
