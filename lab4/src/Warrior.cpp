#include "Warrior.h"

#include <algorithm>

#include <iostream>

void Warrior::displayInfo() const {
    std::cout << "Воин: " << getName()
              << " | HP: " << getHealth() << "/" << getMaxHealth()
              << " | Сила атаки: " << getAttackPower() << '\n';
}

Warrior::Warrior(const std::string& name, int maxHealth, int attackPower)
    : Character(name),
      LivingCharacter(name, maxHealth),
      attackPower_(std::max(0, attackPower)) {
}

Warrior::Warrior(const Warrior& other)
    : Character(other),
      LivingCharacter(other),
      attackPower_(other.attackPower_) {
}

Warrior& Warrior::operator=(const Warrior& other) {
    if (this != &other) {
        LivingCharacter::operator=(other);
        attackPower_ = other.attackPower_;
    }

    return *this;
}

Warrior::~Warrior() = default;

int Warrior::attack() {
    if (!isAlive()) {
        return 0;
    }

    recordDamage(attackPower_);
    return attackPower_;
}

int Warrior::getAttackPower() const {
    return attackPower_;
}