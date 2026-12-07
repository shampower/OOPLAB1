
#ifndef BATTLEMAGE_H
#define BATTLEMAGE_H

#include "Warrior.h"
#include "Mage.h"
#include "Export.h"

class RPG_API Battlemage : public Warrior, public Mage {
public:
    void displayInfo() const override;
    Battlemage(
        const std::string& name,
        int maxHealth,
        int attackPower,
        int magicPower,
        int maxMana,
        int manaCost
    );

    Battlemage(const Battlemage& other);
    Battlemage& operator=(const Battlemage& other);

    ~Battlemage() override;

    int attack() override;

    int physicalAttack();
    int magicalAttack();
};

#endif
