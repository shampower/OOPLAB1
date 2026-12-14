#include "LinearSystem.h"

#include <fstream>
#include <iostream>
#include <string>

/** Read a 3x3 augmented matrix in row order. */
template <typename T>
LinearSystem<T, 3> readSystem(std::istream& input) {
    typename LinearSystem<T, 3>::Matrix a{};
    typename LinearSystem<T, 3>::Vector b{};
    for (std::size_t row = 0; row < a.size(); ++row) {
        for (T& coefficient : a[row]) {
            if (!(input >> coefficient) || !std::isfinite(coefficient)) {
                throw std::runtime_error("Invalid matrix coefficient");
            }
        }
        if (!(input >> b[row]) || !std::isfinite(b[row])) {
            throw std::runtime_error("Invalid right-hand side");
        }
    }
    return {a, b};
}

int main(int argc, char* argv[]) {
    const char* path = argc > 1 ? argv[1] : "systems.txt";
    try {
        std::ifstream input(path);
        if (!input) {
            throw std::runtime_error(std::string("Cannot open ") + path);
        }

        for (int i = 1; i <= 10; ++i) {
            const auto system = readSystem<double>(input);
            std::cout << "System " << i << '\n';
            printSystem(system, std::cout);
            const auto solution = solve(system);
            std::cout << "Cramer: " << solution[0] << ' '
                      << solution[1] << ' ' << solution[2] << "\n\n";

            if (i == 1) {
                LinearSystem<float, 3>::Matrix a{};
                LinearSystem<float, 3>::Vector b{};
                for (std::size_t row = 0; row < a.size(); ++row) {
                    for (std::size_t column = 0; column < a.size(); ++column) {
                        a[row][column] = static_cast<float>(system.coefficients()[row][column]);
                    }
                    b[row] = static_cast<float>(system.constants()[row]);
                }
                LinearSystem<float, 3> genericSystem(a, b);
                scaleEquation(genericSystem, 0, -2.0f);
                const auto genericSolution = solve(genericSystem);
                std::cout << "Gauss after scaling: " << genericSolution[0] << ' '
                          << genericSolution[1] << ' ' << genericSolution[2] << "\n\n";
            }
        }
        std::cout << "Solved double systems: "
                  << LinearSystem<double, 3>::getTotalSystemsSolved() << '\n'
                  << "Solved float systems: "
                  << LinearSystem<float, 3>::getTotalSystemsSolved() << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
