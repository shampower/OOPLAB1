
#ifndef LIVING_CHARACTER_H
#define LIVING_CHARACTER_H

#include "Character.h"

class RPG_API LivingCharacter : public virtual Character {
private:
    int health_;
    int maxHealth_;

public:
    void displayInfo() const override;
    LivingCharacter(const std::string& name, int maxHealth);

    LivingCharacter(const LivingCharacter& other);
    LivingCharacter& operator=(const LivingCharacter& other);

    ~LivingCharacter() override;

    void takeDamage(int damage) override;
    bool isAlive() const override;

    int getHealth() const;
    int getMaxHealth() const;

    void heal(int amount);
};

#endif
