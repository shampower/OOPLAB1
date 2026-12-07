
#include "Character.h"

// Инициализация статических полей
int Character::totalDamageDealt_ = 0;
int Character::topDamage_ = 0;
std::string Character::topDamageDealerName_ = "Нет лидера";

Character::Character(const std::string& name)
    : name_(name), damageDealt_(0) {
}

Character::Character(const Character& other)
    : name_(other.name_), damageDealt_(other.damageDealt_) {
}

Character& Character::operator=(const Character& other) {
    if (this != &other) {
        name_ = other.name_;
        damageDealt_ = other.damageDealt_;
    }

    return *this;
}

Character::~Character() {
}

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

const std::string& Character::getName() const {
    return name_;
}

int Character::getDamageDealt() const {
    return damageDealt_;
}

int Character::getTotalDamageDealt() {
    return totalDamageDealt_;
}

std::string Character::getTopDamageDealer() {
    return topDamageDealerName_;
}

#include <iostream>

void showCharacterStats(const Character& character) {
    std::cout << "Имя: " << character.name_
              << " | Нанесённый урон: " << character.damageDealt_
              << '\n';
}