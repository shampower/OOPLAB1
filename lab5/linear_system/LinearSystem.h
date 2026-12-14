#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <type_traits>

/** @file LinearSystem.h
 *  Fixed-size linear systems and their solvers.
 */

template <typename T, std::size_t N>
class LinearSystem;

template <typename T, std::size_t N>
std::array<T, N> solve(const LinearSystem<T, N>& system);

template <typename T, std::size_t N>
void scaleEquation(LinearSystem<T, N>& system, std::size_t row, T factor);

/** Common storage and per-instantiation count of successful solves. */
template <typename T, std::size_t N>
class LinearSystemStorage {
    static_assert(std::is_floating_point_v<T>, "Only floating point types are allowed");
    static_assert(N > 0, "A system must contain at least one equation");

public:
    using Vector = std::array<T, N>;
    using Matrix = std::array<Vector, N>;

    LinearSystemStorage(const Matrix& coefficients, const Vector& constants)
        : coefficients_(coefficients), constants_(constants) {}

    const Matrix& coefficients() const { return coefficients_; }
    const Vector& constants() const { return constants_; }

    /** Return the number of successful solve calls for this type and size. */
    static std::size_t getTotalSystemsSolved() { return totalSystemsSolved; }

private:
    Matrix coefficients_;
    Vector constants_;
    inline static std::size_t totalSystemsSolved = 0;

    friend Vector solve<T, N>(const LinearSystem<T, N>& system);
    friend void scaleEquation<T, N>(LinearSystem<T, N>& system, std::size_t row, T factor);
};

/** A system of N linear equations in N unknowns. */
template <typename T, std::size_t N>
class LinearSystem : public LinearSystemStorage<T, N> {
public:
    using LinearSystemStorage<T, N>::LinearSystemStorage;
};

/** Multiply both sides of one equation by a finite, nonzero factor. */
template <typename T, std::size_t N>
void scaleEquation(LinearSystem<T, N>& system, std::size_t row, T factor) {
    if (!std::isfinite(factor) || factor == T{}) {
        throw std::invalid_argument("Scale factor must be finite and nonzero");
    }

    auto scaledRow = system.coefficients_.at(row);
    for (T& coefficient : scaledRow) {
        coefficient *= factor;
    }
    const T scaledConstant = system.constants_[row] * factor;
    system.coefficients_[row] = scaledRow;
    system.constants_[row] = scaledConstant;
}

/** Print the augmented matrix, with one equation per line. */
template <typename T, std::size_t N>
void printSystem(const LinearSystem<T, N>& system, std::ostream& output) {
    for (std::size_t row = 0; row < N; ++row) {
        for (const T coefficient : system.coefficients()[row]) {
            output << coefficient << ' ';
        }
        output << "| " << system.constants()[row] << '\n';
    }
}

