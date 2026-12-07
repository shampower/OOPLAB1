
#ifndef WARRIOR_H
#define WARRIOR_H

#include "LivingCharacter.h"
#include "Export.h"

class RPG_API Warrior : public virtual LivingCharacter {
private:
    int attackPower_;

public:
    void displayInfo() const override;
    Warrior(const std::string& name, int maxHealth, int attackPower);

    Warrior(const Warrior& other);
    Warrior& operator=(const Warrior& other);

    ~Warrior() override;

    int attack() override;

    int getAttackPower() const;
};

#endif
