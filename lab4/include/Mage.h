
#ifndef MAGE_H
#define MAGE_H

#include "LivingCharacter.h"
#include "Export.h"

class RPG_API Mage : public virtual LivingCharacter {
private:
    int magicPower_;
    int mana_;
    int maxMana_;
    int manaCost_;

public:
    void displayInfo() const override;
    Mage(
        const std::string& name,
        int maxHealth,
        int magicPower,
        int maxMana,
        int manaCost
    );

    Mage(const Mage& other);
    Mage& operator=(const Mage& other);

    ~Mage() override;

    int attack() override;

    void restoreMana(int amount);

    int getMana() const;
    int getMaxMana() const;
    int getMagicPower() const;
};

#endif
