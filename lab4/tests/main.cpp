
#include "Warrior.h"
#include "Mage.h"
#include "Battlemage.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>
#include <stdexcept>
#include <string>

/** @brief Loads character objects from a text file. @param filename Input file path. @return Collection of polymorphic character objects. @throws std::runtime_error If the file or its records are invalid. */
std::vector<std::unique_ptr<Character>> loadCharacters(
    const std::string& filename
) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }

    std::vector<std::unique_ptr<Character>> characters;
    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;

        if (line.empty()) {
            continue;
        }

        std::istringstream input(line);

        char type;
        std::string name;

        if (!(input >> type >> name)) {
            throw std::runtime_error(
                "Некорректная запись в строке " +
                std::to_string(lineNumber)
            );
        }

        if (type == 'W') {
            int health, attackPower;

            if (!(input >> health >> attackPower)) {
                throw std::runtime_error("Ошибка данных Warrior");
            }

            characters.push_back(
                std::make_unique<Warrior>(name, health, attackPower)
            );
        }
        else if (type == 'M') {
            int health, magicPower, maxMana, manaCost;

            if (!(input >> health >> magicPower >> maxMana >> manaCost)) {
                throw std::runtime_error("Ошибка данных Mage");
            }

            characters.push_back(
                std::make_unique<Mage>(
                    name, health, magicPower, maxMana, manaCost
                )
            );
        }
        else if (type == 'B') {
            int health, attackPower, magicPower, maxMana, manaCost;

            if (!(input >> health >> attackPower >> magicPower
                       >> maxMana >> manaCost)) {
                throw std::runtime_error("Ошибка данных Battlemage");
            }

            characters.push_back(
                std::make_unique<Battlemage>(
                    name, health, attackPower,
                    magicPower, maxMana, manaCost
                )
            );
        }
        else {
            throw std::runtime_error(
                "Неизвестный тип персонажа в строке " +
                std::to_string(lineNumber)
            );
        }

        std::string extra;

        if (input >> extra) {
            throw std::runtime_error(
                "Лишние данные в строке " +
                std::to_string(lineNumber)
            );
        }
    }

    if (characters.size() != 10) {
        throw std::runtime_error(
            "Ожидалось 10 персонажей, загружено: " +
            std::to_string(characters.size())
        );
    }

    return characters;
}

/** @brief Displays information about all loaded characters. @param characters Collection of characters. */
void showAllCharacters(
    const std::vector<std::unique_ptr<Character>>& characters
) {
    for (const auto& character : characters) {
        character->displayInfo();
    }
}

/** @brief Performs a battle turn between two characters. @param attacker Attacking character. @param defender Defending character. */
void battle(Character& attacker, Character& defender) {
    int damage = attacker.attack();

    std::cout << attacker.getName()
              << " атакует " << defender.getName()
              << " и наносит " << damage << " урона\n";

    defender.takeDamage(damage);

    std::cout << "Осталось здоровья у "
              << defender.getName() << ": "
              << (defender.isAlive() ? "персонаж жив" : "персонаж побеждён")
              << '\n';
}

/** @brief Runs the RPG character demonstration and tests. @return Zero on success, non-zero on error. */
int main() {
    try {
        std::cout << "========== ЗАГРУЗКА ПЕРСОНАЖЕЙ ==========\n";

        auto characters = loadCharacters("tests/test_data.txt");

        std::cout << "Загружено персонажей: "
                  << characters.size() << "\n\n";

        std::cout << "========== ИНФОРМАЦИЯ О ПЕРСОНАЖАХ ==========\n";
        showAllCharacters(characters);

        std::cout << "\n========== БОЕВАЯ СЦЕНА ==========\n";

        battle(*characters[0], *characters[4]);
        battle(*characters[7], *characters[1]);

        std::cout << "\n========== МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ ==========\n";

        auto* battlemage =
            dynamic_cast<Battlemage*>(characters[7].get());

        if (battlemage != nullptr) {
            std::cout << "Физическая атака: "
                      << battlemage->physicalAttack() << '\n';

            std::cout << "Магическая атака: "
                      << battlemage->magicalAttack() << '\n';
        }

        std::cout << "\n========== КОПИРОВАНИЕ ==========\n";

        Warrior original("Original", 150, 30);
        Warrior copy(original);

        std::cout << "Оригинал:\n";
        original.displayInfo();

        std::cout << "Копия:\n";
        copy.displayInfo();

        copy.takeDamage(50);

        std::cout << "\nПосле получения урона копией:\n";
        std::cout << "Оригинал:\n";
        original.displayInfo();

        std::cout << "Копия:\n";
        copy.displayInfo();

        std::cout << "\n========== ОПЕРАТОР ПРИСВАИВАНИЯ ==========\n";

        Mage mage1("MageOne", 100, 40, 100, 20);
        Mage mage2("MageTwo", 80, 20, 50, 10);

        // Уменьшаем ману оригинала
        mage1.attack();

        // Присваиваем состояние оригинала копии
        mage2 = mage1;

        // Изменяем только копию
        mage2.takeDamage(20);
        mage2.restoreMana(10);

        std::cout << "Оригинал после изменения копии:\n";
        mage1.displayInfo();

        std::cout << "Копия после изменений:\n";
        mage2.displayInfo();

        std::cout << "\n========== ДРУЖЕСТВЕННАЯ ФУНКЦИЯ ==========\n";

        for (const auto& character : characters) {
            showCharacterStats(*character);
        }

        std::cout << "\n========== СТАТИСТИКА ==========\n";

        std::cout << "Общий нанесённый урон: "
                  << Character::getTotalDamageDealt() << '\n';

        std::cout << "Лидер по урону: "
                  << Character::getTopDamageDealer() << '\n';

    }
    catch (const std::exception& error) {
        std::cerr << "\nОШИБКА: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
