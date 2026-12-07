#ifndef LIVING_CHARACTER_H
#define LIVING_CHARACTER_H

#include "Character.h"

/**
 * @brief Abstract intermediate class representing a living character.
 *
 * Implements health management and damage reception.
 * Uses virtual inheritance to prevent duplicate Character subobjects.
 */
class RPG_API LivingCharacter : public virtual Character {
private:
    int health_; ///< Current health points.
    int maxHealth_; ///< Maximum health points.

public:
    /** @brief Displays health and character information. */
    void displayInfo() const override;

    /**
     * @brief Constructs a living character.
     * @param name Character name.
     * @param maxHealth Maximum health points.
     */
    LivingCharacter(const std::string& name, int maxHealth);

    /** @brief Copy constructor. */
    LivingCharacter(const LivingCharacter& other);

    /** @brief Copy assignment operator. */
    LivingCharacter& operator=(const LivingCharacter& other);

    /** @brief Virtual destructor. */
    ~LivingCharacter() override;

    /**
     * @brief Reduces current health by incoming damage.
     * @param damage Incoming damage amount.
     */
    void takeDamage(int damage) override;

    /** @brief Checks whether current health is above zero. */
    bool isAlive() const override;

    /** @brief Gets current health points. */
    int getHealth() const;

    /** @brief Gets maximum health points. */
    int getMaxHealth() const;

    /**
     * @brief Restores health without exceeding maximum health.
     * @param amount Amount of health to restore.
     */
    void heal(int amount);
};

#endif
