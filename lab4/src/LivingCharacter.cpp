
#include "LivingCharacter.h"

#include <algorithm>

#include <iostream>

void LivingCharacter::displayInfo() const {
    std::cout << "Персонаж: " << getName()
              << " | Здоровье: " << getHealth()
              << "/" << getMaxHealth() << '\n';
}

LivingCharacter::LivingCharacter(const std::string& name, int maxHealth)
    : Character(name),
      health_(std::max(1, maxHealth)),
      maxHealth_(std::max(1, maxHealth)) {
}

LivingCharacter::LivingCharacter(const LivingCharacter& other)
    : Character(other),
      health_(other.health_),
      maxHealth_(other.maxHealth_) {
}

LivingCharacter& LivingCharacter::operator=(const LivingCharacter& other) {
    if (this != &other) {
        Character::operator=(other);
        health_ = other.health_;
        maxHealth_ = other.maxHealth_;
    }

    return *this;
}

LivingCharacter::~LivingCharacter() = default;

void LivingCharacter::takeDamage(int damage) {
    if (damage <= 0 || !isAlive()) {
        return;
    }

    health_ = std::max(0, health_ - damage);
}

bool LivingCharacter::isAlive() const {
    return health_ > 0;
}

int LivingCharacter::getHealth() const {
    return health_;
}

int LivingCharacter::getMaxHealth() const {
    return maxHealth_;
}

void LivingCharacter::heal(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }

    health_ = std::min(maxHealth_, health_ + amount);
}
