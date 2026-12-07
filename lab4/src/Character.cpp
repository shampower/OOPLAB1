
#include "Character.h"
#include <iostream>

/**
 * @brief Initializes the static damage statistics.
 *
 * These variables store the total damage dealt by all characters
 * and information about the character with the highest damage.
 */
int Character::totalDamageDealt_ = 0;
int Character::topDamage_ = 0;
std::string Character::topDamageDealerName_ = "No leader";

/**
 * @brief Constructs a character with the specified name.
 * @param name Character's name.
 */
Character::Character(const std::string& name)
    : name_(name), damageDealt_(0) {
}

/**
 * @brief Copy constructor.
 * @param other Character to copy.
 */
Character::Character(const Character& other)
    : name_(other.name_), damageDealt_(other.damageDealt_) {
}

/**
 * @brief Copy assignment operator.
 * @param other Character to copy.
 * @return Reference to the current object.
 */
Character& Character::operator=(const Character& other) {
    if (this != &other) {
        name_ = other.name_;
        damageDealt_ = other.damageDealt_;
    }

    return *this;
}

/**
 * @brief Virtual destructor.
 */
Character::~Character() {
}

/**
 * @brief Records damage dealt by this character.
 *
 * Updates both the character's personal damage and global statistics.
 * The top damage dealer is updated when a new record is reached.
 *
 * @param damage Amount of damage dealt.
 */
void Character::recordDamage(int damage) {
    if (damage <= 0) {
        return;
    }

    damageDealt_ += damage;
    totalDamageDealt_ += damage;

    if (damageDealt_ > topDamage_) {
        topDamage_ = damageDealt_;
        topDamageDealerName_ = name_;
    }
}

/**
 * @brief Returns the character's name.
 * @return Constant reference to the name.
 */
const std::string& Character::getName() const {
    return name_;
}

/**
 * @brief Returns the total damage dealt by this character.
 * @return Personal damage value.
 */
int Character::getDamageDealt() const {
    return damageDealt_;
}

/**
 * @brief Returns the total damage dealt by all characters.
 * @return Global damage value.
 */
int Character::getTotalDamageDealt() {
    return totalDamageDealt_;
}

/**
 * @brief Returns the name of the top damage dealer.
 * @return Name of the character with the highest personal damage.
 */
std::string Character::getTopDamageDealer() {
    return topDamageDealerName_;
}

/**
 * @brief Displays damage statistics of a character.
 * @param character Character whose statistics are displayed.
 */
void showCharacterStats(const Character& character) {
    std::cout << "Name: " << character.name_
              << " | Damage dealt: " << character.damageDealt_
              << '\n';
}
