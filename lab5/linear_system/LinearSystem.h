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

/** Solve by Gaussian elimination with partial pivoting.
 *  @throws std::domain_error if a pivot is numerically zero.
 */
template <typename T, std::size_t N>
std::array<T, N> solve(const LinearSystem<T, N>& system) {
    auto a = system.coefficients_;
    auto b = system.constants_;
    const T tolerance = std::numeric_limits<T>::epsilon() * static_cast<T>(N);

    // Normalize each row to make the pivot tolerance independent of row scaling.
    for (std::size_t row = 0; row < N; ++row) {
        T scale = 0;
        for (const T coefficient : a[row]) {
            scale = std::max(scale, std::abs(coefficient));
        }
        if (scale == T{}) {
            throw std::domain_error("System has no unique solution");
        }
        for (T& coefficient : a[row]) {
            coefficient /= scale;
        }
        b[row] /= scale;
    }

    for (std::size_t column = 0; column < N; ++column) {
        std::size_t pivot = column;
        for (std::size_t row = column + 1; row < N; ++row) {
            if (std::abs(a[row][column]) > std::abs(a[pivot][column])) {
                pivot = row;
            }
        }
        if (std::abs(a[pivot][column]) <= tolerance) {
            throw std::domain_error("System has no unique numerical solution");
        }
        std::swap(a[column], a[pivot]);
        std::swap(b[column], b[pivot]);

        for (std::size_t row = column + 1; row < N; ++row) {
            const T factor = a[row][column] / a[column][column];
            a[row][column] = 0;
            for (std::size_t next = column + 1; next < N; ++next) {
                a[row][next] -= factor * a[column][next];
            }
            b[row] -= factor * b[column];
        }
    }

    std::array<T, N> result{};
    for (std::size_t row = N; row-- > 0;) {
        T remainder = b[row];
        for (std::size_t column = row + 1; column < N; ++column) {
            remainder -= a[row][column] * result[column];
        }
        result[row] = remainder / a[row][row];
    }
    ++system.totalSystemsSolved;
    return result;
}

