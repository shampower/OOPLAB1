
#include "Mage.h"

#include <algorithm>

#include <iostream>

void Mage::displayInfo() const {
    std::cout << "Маг: " << getName()
              << " | HP: " << getHealth() << "/" << getMaxHealth()
              << " | Мана: " << getMana() << "/" << getMaxMana()
              << " | Магия: " << getMagicPower() << '\n';
}

Mage::Mage(
    const std::string& name,
    int maxHealth,
    int magicPower,
    int maxMana,
    int manaCost
)
    : Character(name),
      LivingCharacter(name, maxHealth),
      magicPower_(std::max(0, magicPower)),
      mana_(maxMana > 0 ? maxMana : 1),
      maxMana_(maxMana > 0 ? maxMana : 1),
      manaCost_(std::max(0, manaCost)) {
}

Mage::Mage(const Mage& other)
    : Character(other),
      LivingCharacter(other),
      magicPower_(other.magicPower_),
      mana_(other.mana_),
      maxMana_(other.maxMana_),
      manaCost_(other.manaCost_) {
}

Mage& Mage::operator=(const Mage& other) {
    if (this != &other) {
        LivingCharacter::operator=(other);

        magicPower_ = other.magicPower_;
        mana_ = other.mana_;
        maxMana_ = other.maxMana_;
        manaCost_ = other.manaCost_;
    }

    return *this;
}

Mage::~Mage() = default;

int Mage::attack() {
    if (!isAlive() || mana_ < manaCost_) {
        return 0;
    }

    mana_ -= manaCost_;

    recordDamage(magicPower_);

    return magicPower_;
}

void Mage::restoreMana(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }

    mana_ = std::min(maxMana_, mana_ + amount);
}

int Mage::getMana() const {
    return mana_;
}

int Mage::getMaxMana() const {
    return maxMana_;
}

int Mage::getMagicPower() const {
    return magicPower_;
}
