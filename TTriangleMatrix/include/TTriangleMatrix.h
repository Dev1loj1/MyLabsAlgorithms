#pragma once

#include "TMatrix.h"

#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <stdexcept>

// Square upper-triangular matrix. Row r stores only columns [r, order()).
template <typename T>
class TTriangleMatrix : private TMathVector<TMathVector<T>> {
    using Row = TMathVector<T>;
    using Base = TMathVector<Row>;

public:
    class RowProxy {
    public:
        T& operator[](std::size_t column) { return matrix_.element(row_, column); }

    private:
        RowProxy(TTriangleMatrix& matrix, std::size_t row) : matrix_(matrix), row_(row) {}

        TTriangleMatrix& matrix_;
        std::size_t row_;
        friend class TTriangleMatrix;
    };

    class ConstRowProxy {
    public:
        const T& operator[](std::size_t column) const { return matrix_.element(row_, column); }

    private:
        ConstRowProxy(const TTriangleMatrix& matrix, std::size_t row) : matrix_(matrix), row_(row) {}

        const TTriangleMatrix& matrix_;
        std::size_t row_;
        friend class TTriangleMatrix;
    };

    TTriangleMatrix() = default;
    explicit TTriangleMatrix(std::size_t size);
    TTriangleMatrix(std::initializer_list<std::initializer_list<T>> rows);

    std::size_t order() const noexcept { return Base::size(); }
    std::size_t stored_elements() const noexcept;
    std::size_t row_storage_size(std::size_t row) const;

    RowProxy operator[](std::size_t row);
    ConstRowProxy operator[](std::size_t row) const;
    T& at(std::size_t row, std::size_t column);
    const T& at(std::size_t row, std::size_t column) const;

    TTriangleMatrix operator+(const TTriangleMatrix& other) const;
    TTriangleMatrix operator-(const TTriangleMatrix& other) const;
    TTriangleMatrix operator*(const TTriangleMatrix& other) const;
    TTriangleMatrix operator*(const T& scalar) const;
    TTriangleMatrix& operator+=(const TTriangleMatrix& other);
    TTriangleMatrix& operator-=(const TTriangleMatrix& other);
    TTriangleMatrix& operator*=(const T& scalar);

    T trace() const;
    TMatrix<T> to_matrix() const;

    friend bool operator==(const TTriangleMatrix& left, const TTriangleMatrix& right) {
        return static_cast<const Base&>(left) == static_cast<const Base&>(right);
    }

    friend bool operator!=(const TTriangleMatrix& left, const TTriangleMatrix& right) {
        return !(left == right);
    }

    template <typename U>
    friend TTriangleMatrix<U> operator*(const U& scalar, const TTriangleMatrix<U>& matrix);

    template <typename U>
    friend std::ostream& operator<<(std::ostream& out, const TTriangleMatrix<U>& matrix);

private:
    mutable T zero_{};

    Row& stored_row(std::size_t row) { return Base::operator[](row); }
    const Row& stored_row(std::size_t row) const { return Base::operator[](row); }
    T& element(std::size_t row, std::size_t column);
    const T& element(std::size_t row, std::size_t column) const;
    void check_row(std::size_t row) const;
    void check_indices(std::size_t row, std::size_t column) const;
    void require_same_order(const TTriangleMatrix& other) const;
};

template <typename T>
TTriangleMatrix<T>::TTriangleMatrix(std::size_t size) : Base(size) {
    for (std::size_t row = 0; row < size; ++row) {
        stored_row(row) = Row(size - row);
        stored_row(row).shrink_to_fit();
    }
}

template <typename T>
TTriangleMatrix<T>::TTriangleMatrix(std::initializer_list<std::initializer_list<T>> rows)
    : TTriangleMatrix(rows.size()) {
    const std::size_t size = rows.size();
    std::size_t row = 0;
    for (const auto& values : rows) {
        if (values.size() != size) {
            throw std::invalid_argument("TTriangleMatrix must be square");
        }

        std::size_t column = 0;
        for (const auto& value : values) {
            if (column < row) {
                if (value != T{}) {
                    throw std::invalid_argument("Elements below the diagonal must be zero");
                }
            } else {
                stored_row(row)[column - row] = value;
            }
            ++column;
        }
        ++row;
    }
}

template <typename T>
std::size_t TTriangleMatrix<T>::stored_elements() const noexcept {
    std::size_t count = 0;
    for (std::size_t row = 0; row < order(); ++row) count += stored_row(row).size();
    return count;
}

template <typename T>
std::size_t TTriangleMatrix<T>::row_storage_size(std::size_t row) const {
    check_row(row);
    return stored_row(row).size();
}

template <typename T>
typename TTriangleMatrix<T>::RowProxy TTriangleMatrix<T>::operator[](std::size_t row) {
    check_row(row);
    return RowProxy(*this, row);
}

template <typename T>
typename TTriangleMatrix<T>::ConstRowProxy TTriangleMatrix<T>::operator[](std::size_t row) const {
    check_row(row);
    return ConstRowProxy(*this, row);
}

template <typename T>
T& TTriangleMatrix<T>::at(std::size_t row, std::size_t column) {
    check_indices(row, column);
    return element(row, column);
}

template <typename T>
const T& TTriangleMatrix<T>::at(std::size_t row, std::size_t column) const {
    check_indices(row, column);
    return element(row, column);
}

template <typename T>
T& TTriangleMatrix<T>::element(std::size_t row, std::size_t column) {
    check_indices(row, column);
    if (column < row) {
        // Writes below the diagonal affect only this discarded placeholder.
        zero_ = T{};
        return zero_;
    }
    return stored_row(row)[column - row];
}

template <typename T>
const T& TTriangleMatrix<T>::element(std::size_t row, std::size_t column) const {
    check_indices(row, column);
    if (column < row) {
        zero_ = T{};
        return zero_;
    }
    return stored_row(row)[column - row];
}

template <typename T>
TTriangleMatrix<T> TTriangleMatrix<T>::operator+(const TTriangleMatrix& other) const {
    TTriangleMatrix result(*this);
    return result += other;
}

template <typename T>
TTriangleMatrix<T> TTriangleMatrix<T>::operator-(const TTriangleMatrix& other) const {
    TTriangleMatrix result(*this);
    return result -= other;
}

template <typename T>
TTriangleMatrix<T> TTriangleMatrix<T>::operator*(const TTriangleMatrix& other) const {
    require_same_order(other);
    TTriangleMatrix result(order());
    for (std::size_t row = 0; row < order(); ++row) {
        for (std::size_t column = row; column < order(); ++column) {
            T value{};
            for (std::size_t index = row; index <= column; ++index) {
                value += stored_row(row)[index - row] * other.stored_row(index)[column - index];
            }
            result.stored_row(row)[column - row] = value;
        }
    }
    return result;
}

template <typename T>
TTriangleMatrix<T> TTriangleMatrix<T>::operator*(const T& scalar) const {
    TTriangleMatrix result(*this);
    return result *= scalar;
}

template <typename T>
TTriangleMatrix<T>& TTriangleMatrix<T>::operator+=(const TTriangleMatrix& other) {
    require_same_order(other);
    for (std::size_t row = 0; row < order(); ++row) stored_row(row) += other.stored_row(row);
    return *this;
}

template <typename T>
TTriangleMatrix<T>& TTriangleMatrix<T>::operator-=(const TTriangleMatrix& other) {
    require_same_order(other);
    for (std::size_t row = 0; row < order(); ++row) stored_row(row) -= other.stored_row(row);
    return *this;
}

template <typename T>
TTriangleMatrix<T>& TTriangleMatrix<T>::operator*=(const T& scalar) {
    for (std::size_t row = 0; row < order(); ++row) stored_row(row) *= scalar;
    return *this;
}

template <typename T>
T TTriangleMatrix<T>::trace() const {
    T result{};
    for (std::size_t row = 0; row < order(); ++row) result += stored_row(row)[0];
    return result;
}

template <typename T>
TMatrix<T> TTriangleMatrix<T>::to_matrix() const {
    TMatrix<T> result(order());
    for (std::size_t row = 0; row < order(); ++row) {
        for (std::size_t column = row; column < order(); ++column) {
            result[row][column] = stored_row(row)[column - row];
        }
    }
    return result;
}

template <typename T>
void TTriangleMatrix<T>::check_row(std::size_t row) const {
    if (row >= order()) throw std::out_of_range("TTriangleMatrix row index");
}

template <typename T>
void TTriangleMatrix<T>::check_indices(std::size_t row, std::size_t column) const {
    if (row >= order() || column >= order()) {
        throw std::out_of_range("TTriangleMatrix index");
    }
}

template <typename T>
void TTriangleMatrix<T>::require_same_order(const TTriangleMatrix& other) const {
    if (order() != other.order()) throw std::invalid_argument("Different matrix orders");
}

template <typename T>
TTriangleMatrix<T> operator*(const T& scalar, const TTriangleMatrix<T>& matrix) {
    return matrix * scalar;
}

template <typename T>
std::ostream& operator<<(std::ostream& out, const TTriangleMatrix<T>& matrix) {
    for (std::size_t row = 0; row < matrix.order(); ++row) {
        out << "[ ";
        for (std::size_t column = 0; column < matrix.order(); ++column) {
            if (column < row) out << T{};
            else out << matrix.stored_row(row)[column - row];
            if (column + 1 != matrix.order()) out << ' ';
        }
        out << " ]";
        if (row + 1 != matrix.order()) out << '\n';
    }
    return out;
}
