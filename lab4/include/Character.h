#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include "Export.h"

class Character;

/** @brief Displays damage statistics for a character.
 *  @param character Character whose statistics are displayed.
 */
RPG_API void showCharacterStats(const Character& character);

/**
 * @brief Abstract base class for all RPG characters.
 *
 * Stores the character name and damage statistics.
 * Defines the common interface for attacks, damage and health state.
 */
class RPG_API Character {
private:
    std::string name_; ///< Character name.
    int damageDealt_; ///< Total damage dealt by this character.

    static int totalDamageDealt_; ///< Total damage dealt by all characters.
    static int topDamage_; ///< Highest individual damage total.
    static std::string topDamageDealerName_; ///< Name of the top damage dealer.

protected:
    /**
     * @brief Adds damage to character and global statistics.
     * @param damage Amount of damage dealt.
     */
    void recordDamage(int damage);

    friend RPG_API void showCharacterStats(const Character& character);

public:
    /**
     * @brief Constructs a character.
     * @param name Character name.
     */
    explicit Character(const std::string& name);

    /**
     * @brief Copy constructor.
     * @param other Character to copy.
     */
    Character(const Character& other);

    /**
     * @brief Copy assignment operator.
     * @param other Character to copy.
     * @return Reference to the current object.
     */
    Character& operator=(const Character& other);

    /** @brief Virtual destructor. */
    virtual ~Character();

    /** @brief Displays character information. */
    virtual void displayInfo() const = 0;

    /**
     * @brief Performs an attack.
     * @return Damage dealt by the attack.
     */
    virtual int attack() = 0;

    /**
     * @brief Applies incoming damage.
     * @param damage Incoming damage amount.
     */
    virtual void takeDamage(int damage) = 0;

    /**
     * @brief Checks whether the character is alive.
     * @return True if the character is alive.
     */
    virtual bool isAlive() const = 0;

    /** @brief Gets the character name. */
    const std::string& getName() const;

    /** @brief Gets the total damage dealt by this character. */
    int getDamageDealt() const;

    /** @brief Gets total damage dealt by all characters. */
    static int getTotalDamageDealt();

    /** @brief Gets the name of the character with the highest damage total. */
    static std::string getTopDamageDealer();
};

#endif
