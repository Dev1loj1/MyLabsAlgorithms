#include <gtest/gtest.h>

#include "TTriangleMatrix.h"

#include <sstream>

TEST(TTriangleMatrix, StoresOnlyUpperTriangle) {
    const TTriangleMatrix<int> matrix{
        {3, 4, 3, 0, 0},
        {0, 4, 3, 5, 1},
        {0, 0, 3, 5, 1},
        {0, 0, 0, 5, 1},
        {0, 0, 0, 0, 1},
    };

    EXPECT_EQ(matrix.stored_elements(), 15u);
    EXPECT_EQ(matrix.row_storage_size(0), 5u);
    EXPECT_EQ(matrix.row_storage_size(2), 3u);
    EXPECT_EQ(matrix.row_storage_size(4), 1u);
}

TEST(TTriangleMatrix, ProvidesLogicalTwoDimensionalAccess) {
    TTriangleMatrix<int> matrix{{1, 2, 3}, {0, 4, 5}, {0, 0, 6}};
    matrix[1][2] = -5;
    EXPECT_EQ(matrix[1][2], -5);
    EXPECT_EQ(matrix[2][0], 0);

    matrix[2][0] = 99; // The selected policy is to ignore writes below the diagonal.
    EXPECT_EQ(matrix[2][0], 0);
}

TEST(TTriangleMatrix, ValidatesConstructionAndIndices) {
    EXPECT_THROW((TTriangleMatrix<int>{{1, 2}, {0, 3}, {0, 0}}), std::invalid_argument);
    EXPECT_THROW((TTriangleMatrix<int>{{1, 2}, {7, 3}}), std::invalid_argument);

    const TTriangleMatrix<int> matrix(2);
    EXPECT_THROW(matrix[2][0], std::out_of_range);
    EXPECT_THROW(matrix.at(0, 2), std::out_of_range);
}

TEST(TTriangleMatrix, SupportsArithmetic) {
    const TTriangleMatrix<int> first{{1, 2}, {0, 3}};
    const TTriangleMatrix<int> second{{4, 5}, {0, 6}};

    EXPECT_EQ(first + second, (TTriangleMatrix<int>{{5, 7}, {0, 9}}));
    EXPECT_EQ(second - first, (TTriangleMatrix<int>{{3, 3}, {0, 3}}));
    EXPECT_EQ(first * second, (TTriangleMatrix<int>{{4, 17}, {0, 18}}));
    EXPECT_EQ(2 * first, (TTriangleMatrix<int>{{2, 4}, {0, 6}}));
    EXPECT_EQ(first.trace(), 4);
}

TEST(TTriangleMatrix, RejectsOperationsWithDifferentOrders) {
    const TTriangleMatrix<int> small(2);
    const TTriangleMatrix<int> large(3);
    EXPECT_THROW(small + large, std::invalid_argument);
    EXPECT_THROW(small * large, std::invalid_argument);
}

TEST(TTriangleMatrix, ConvertsToRegularMatrix) {
    const TTriangleMatrix<int> triangle{{1, 2}, {0, 3}};
    EXPECT_EQ(triangle.to_matrix(), (TMatrix<int>{{1, 2}, {0, 3}}));
}

TEST(TTriangleMatrix, PrintsFullMatrixForm) {
    const TTriangleMatrix<int> matrix{{1, 2, 3}, {0, 4, 5}, {0, 0, 6}};
    std::ostringstream output;
    output << matrix;
    EXPECT_EQ(output.str(), "[ 1 2 3 ]\n[ 0 4 5 ]\n[ 0 0 6 ]");
}
