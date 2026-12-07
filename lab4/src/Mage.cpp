
#include "Mage.h"

#include <algorithm>

#include <iostream>

/** @brief Displays mage statistics, including health and mana. */
void Mage::displayInfo() const {
    std::cout << "Маг: " << getName()
              << " | HP: " << getHealth() << "/" << getMaxHealth()
              << " | Мана: " << getMana() << "/" << getMaxMana()
              << " | Магия: " << getMagicPower() << '\n';
}

/** @brief Constructs a mage with health, magic power and mana parameters. */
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

/** @brief Copy constructor. @param other Mage to copy. */
Mage::Mage(const Mage& other)
    : Character(other),
      LivingCharacter(other),
      magicPower_(other.magicPower_),
      mana_(other.mana_),
      maxMana_(other.maxMana_),
      manaCost_(other.manaCost_) {
}

/** @brief Assigns another mage state, including mana. @param other Source mage. @return Reference to this object. */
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

/** @brief Destructor. */
Mage::~Mage() = default;

/** @brief Performs a magical attack if enough mana is available. @return Damage dealt. */
int Mage::attack() {
    if (!isAlive() || mana_ < manaCost_) {
        return 0;
    }

    mana_ -= manaCost_;

    recordDamage(magicPower_);

    return magicPower_;
}

/** @brief Restores mana without exceeding its maximum. @param amount Amount of mana to restore. */
void Mage::restoreMana(int amount) {
    if (amount <= 0 || !isAlive()) {
        return;
    }

    mana_ = std::min(maxMana_, mana_ + amount);
}

/** @brief Returns current mana. @return Current mana. */
int Mage::getMana() const {
    return mana_;
}

/** @brief Returns maximum mana. @return Maximum mana. */
int Mage::getMaxMana() const {
    return maxMana_;
}

/** @brief Returns magical attack power. @return Magic power. */
int Mage::getMagicPower() const {
    return magicPower_;
}
