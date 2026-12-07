#ifndef WARRIOR_H
#define WARRIOR_H

#include "LivingCharacter.h"
#include "Export.h"

/**
 * @brief Warrior class specializing in physical attacks.
 *
 * Virtually inherits LivingCharacter to support multiple inheritance
 * in the Battlemage class.
 */
class RPG_API Warrior : public virtual LivingCharacter {
private:
    int attackPower_; ///< Physical attack damage.

public:
    /** @brief Displays warrior information. */
    void displayInfo() const override;

    /**
     * @brief Constructs a warrior.
     * @param name Character name.
     * @param maxHealth Maximum health points.
     * @param attackPower Physical attack damage.
     */
    Warrior(const std::string& name, int maxHealth, int attackPower);

    /** @brief Copy constructor. */
    Warrior(const Warrior& other);

    /** @brief Copy assignment operator. */
    Warrior& operator=(const Warrior& other);

    /** @brief Virtual destructor. */
    ~Warrior() override;

    /**
     * @brief Performs a physical attack.
     * @return Physical damage dealt.
     */
    int attack() override;

    /** @brief Gets physical attack power. */
    int getAttackPower() const;
};

#endif
