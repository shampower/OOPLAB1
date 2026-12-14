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

