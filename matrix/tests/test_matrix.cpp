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

TEST(Matrix, Sum2)
{
    const int r = 10, c = 15;
    Matrix<int> m1(r, c);
    Matrix<int> m2(r, c);

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            m1(i, j) = i * j;
            m2(i, j) = i * j;
        }
    }

    Matrix<int> m3(r, c);
    m3 = m1 + m2;

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            EXPECT_EQ(m3(i, j), 2 * j * i);
    }
}

TEST(Matrix, Sum1)
{
    const int r = 10, c = 15;
    Matrix<int> m1(r, c);
    Matrix<int> m2(r, c);

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            m1(i, j) = i * j;
            m2(i, j) = i * j;
        }
    }

    Matrix<int> m3(r, c);
    m3 = m1;

    m1 += m2;
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            EXPECT_EQ(2 * m3(i, j), m1(i, j));
    }
}

TEST(Matrix, Diff2)
{
    const int r = 10, c = 15;
    Matrix<int> m1(r, c);
    Matrix<int> m2(r, c);

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            m1(i, j) = i * j;
            m2(i, j) = 2 * i * j;
        }
    }

    Matrix<int> m3(r, c);
    m3 = m1 - m2;

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            EXPECT_EQ(m3(i, j), -1 * j * i);
    }
}

TEST(Matrix, Diff1)
{
    const int r = 10, c = 15;
    Matrix<int> m1(r, c);
    Matrix<int> m2(r, c);

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            m1(i, j) = i * j;
            m2(i, j) = 2 * i * j;
        }
    }

    Matrix<int> m3(r, c);
    m3 = m1;

    m1 -= m2;
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            EXPECT_EQ(-1 * m3(i, j), m1(i, j));
    }
}

TEST(Matrix, MultR)
{
    const int r = 10, c = 15;
    Matrix<int> m(r, c);

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            m(i, j) = i * j;
        }
    }

    Matrix<int> m1 = m * 2;

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            EXPECT_EQ(m1(i, j), 2 * i * j);
    }
}

TEST(Matrix, MultL)
{
    const int r = 10, c = 15;
    Matrix<int> m(r, c);

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            m(i, j) = i * j;
        }
    }

    Matrix<int> m1 = 2 * m;

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            EXPECT_EQ(m1(i, j), 2 * i * j);
    }
}

TEST(Matrix, MultLR)
{
    const int r = 10, c = 15;
    Matrix<int> m(r, c);

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            m(i, j) = i * j;
        }
    }

    Matrix<int> m1 = 2 * m * 2;

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
            EXPECT_EQ(m1(i, j), 4 * i * j);
    }
}

TEST(Matrix, MultMatrix)
{
    Matrix<int> m1(2, 2);
    Matrix<int> m2(2, 2);

    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
        {
            m1(i, j) = 1;
            m2(i, j) = 1;
        }

    Matrix<int> m3 = m1 * m2;

    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
            EXPECT_EQ(m3(i, j), 2);
    }
}