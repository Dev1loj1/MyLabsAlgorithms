#include "TTriangleMatrix.h"

#include <cstddef>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

using Number = double;

TMatrix<Number> read_matrix(const char* name) {
    std::size_t size = 0;
    std::cout << "Order of matrix " << name << ": ";
    if (!(std::cin >> size)) throw std::runtime_error("Invalid matrix order");

    TMatrix<Number> matrix(size);
    std::cout << "Enter " << size * size << " elements row by row:\n";
    for (std::size_t row = 0; row < size; ++row) {
        for (std::size_t column = 0; column < size; ++column) {
            if (!(std::cin >> matrix[row][column])) throw std::runtime_error("Invalid matrix element");
        }
    }
    return matrix;
}

TTriangleMatrix<Number> read_triangle(const char* name) {
    std::size_t size = 0;
    std::cout << "Order of upper-triangular matrix " << name << ": ";
    if (!(std::cin >> size)) throw std::runtime_error("Invalid matrix order");

    TTriangleMatrix<Number> matrix(size);
    std::cout << "Enter the " << size * (size + 1) / 2
              << " stored elements, row by row from the diagonal:\n";
    for (std::size_t row = 0; row < size; ++row) {
        for (std::size_t column = row; column < size; ++column) {
            if (!(std::cin >> matrix[row][column])) throw std::runtime_error("Invalid matrix element");
        }
    }
    return matrix;
}

void print_menu() {
    std::cout
        << "\nMatrix calculator\n"
        << "1 - add square matrices\n"
        << "2 - subtract square matrices\n"
        << "3 - multiply square matrices\n"
        << "4 - multiply a square matrix by a scalar\n"
        << "5 - transpose a square matrix\n"
        << "6 - trace of a square matrix\n"
        << "7 - add upper-triangular matrices\n"
        << "8 - multiply upper-triangular matrices\n"
        << "0 - exit\n"
        << "Choice: ";
}

void calculate(int choice) {
    if (choice >= 1 && choice <= 3) {
        const auto first = read_matrix("A");
        const auto second = read_matrix("B");
        if (choice == 1) std::cout << "Result:\n" << first + second << '\n';
        if (choice == 2) std::cout << "Result:\n" << first - second << '\n';
        if (choice == 3) std::cout << "Result:\n" << first * second << '\n';
        return;
    }

    if (choice >= 4 && choice <= 6) {
        const auto matrix = read_matrix("A");
        if (choice == 4) {
            Number scalar{};
            std::cout << "Scalar: ";
            if (!(std::cin >> scalar)) throw std::runtime_error("Invalid scalar");
            std::cout << "Result:\n" << matrix * scalar << '\n';
        }
        if (choice == 5) std::cout << "Result:\n" << matrix.transpose() << '\n';
        if (choice == 6) std::cout << "Trace: " << matrix.trace() << '\n';
        return;
    }

    if (choice == 7 || choice == 8) {
        const auto first = read_triangle("A");
        const auto second = read_triangle("B");
        if (choice == 7) std::cout << "Result:\n" << first + second << '\n';
        else std::cout << "Result:\n" << first * second << '\n';
        return;
    }

    throw std::invalid_argument("Unknown menu item");
}

} // namespace

int main() {
    for (;;) {
        print_menu();
        int choice = -1;
        if (!(std::cin >> choice)) {
            std::cout << "Input closed.\n";
            return 0;
        }
        if (choice == 0) return 0;

        try {
            calculate(choice);
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
            if (!std::cin) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }
}
