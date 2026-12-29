#include <gtest/gtest.h>
#include "matrix.hpp"

TEST(Matrix, GetElementByIndex)
{
    const int r = 10, c = 15;
    Matrix<int> m(r, c);

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            m(i, j) = i * j;
    }

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            EXPECT_EQ(m(i, j), j * i);
    }
}