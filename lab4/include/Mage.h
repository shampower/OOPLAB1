#ifndef MAGE_H
#define MAGE_H

#include "LivingCharacter.h"
#include "Export.h"

/**
 * @brief Mage class specializing in magical attacks.
 *
 * Uses mana to perform attacks and supports mana restoration.
 * Virtually inherits LivingCharacter for Battlemage multiple inheritance.
 */
class RPG_API Mage : public virtual LivingCharacter {
private:
    int magicPower_; ///< Magical attack damage.
    int mana_; ///< Current mana points.
    int maxMana_; ///< Maximum mana points.
    int manaCost_; ///< Mana required for one attack.

public:
    /** @brief Displays mage information. */
    void displayInfo() const override;

    /**
     * @brief Constructs a mage.
     * @param name Character name.
     * @param maxHealth Maximum health points.
     * @param magicPower Magical attack damage.
     * @param maxMana Maximum mana points.
     * @param manaCost Mana consumed by one attack.
     */
    Mage(
        const std::string& name,
        int maxHealth,
        int magicPower,
        int maxMana,
        int manaCost
    );

    /** @brief Copy constructor. */
    Mage(const Mage& other);

    /** @brief Copy assignment operator. */
    Mage& operator=(const Mage& other);

    /** @brief Virtual destructor. */
    ~Mage() override;

    /**
     * @brief Performs a magical attack if enough mana is available.
     * @return Magical damage dealt.
     */
    int attack() override;

    /**
     * @brief Restores mana without exceeding maximum mana.
     * @param amount Amount of mana to restore.
     */
    void restoreMana(int amount);

    /** @brief Gets current mana points. */
    int getMana() const;

    /** @brief Gets maximum mana points. */
    int getMaxMana() const;

    /** @brief Gets magical attack power. */
    int getMagicPower() const;
};

#endif
