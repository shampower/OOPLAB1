#ifndef BATTLEMAGE_H
#define BATTLEMAGE_H

#include "Warrior.h"
#include "Mage.h"
#include "Export.h"

/**
 * @brief Battlemage combining warrior and mage abilities.
 *
 * Inherits from both Warrior and Mage.
 * Virtual inheritance ensures that the Battlemage object contains
 * only one shared LivingCharacter and Character base subobject.
 */
class RPG_API Battlemage : public Warrior, public Mage {
public:
    /** @brief Displays battlemage information. */
    void displayInfo() const override;

    /**
     * @brief Constructs a battlemage.
     * @param name Character name.
     * @param maxHealth Maximum health points.
     * @param attackPower Physical attack damage.
     * @param magicPower Magical attack damage.
     * @param maxMana Maximum mana points.
     * @param manaCost Mana consumed by one magical attack.
     */
    Battlemage(
        const std::string& name,
        int maxHealth,
        int attackPower,
        int magicPower,
        int maxMana,
        int manaCost
    );

    /** @brief Copy constructor. */
    Battlemage(const Battlemage& other);

    /** @brief Copy assignment operator. */
    Battlemage& operator=(const Battlemage& other);

    /** @brief Virtual destructor. */
    ~Battlemage() override;

    /**
     * @brief Performs the default battlemage attack.
     * @return Damage dealt by the attack.
     */
    int attack() override;

    /**
     * @brief Performs a physical attack using Warrior abilities.
     * @return Physical damage dealt.
     */
    int physicalAttack();

    /**
     * @brief Performs a magical attack using Mage abilities.
     * @return Magical damage dealt.
     */
    int magicalAttack();
};

#endif
