#ifndef MATRIX_HPP

#define MATRIX_HPP
#include <iostream>
#include <exception>

template <typename T>
class Matrix
{
private:
    T *matrix;
    unsigned int row;
    unsigned int colom;

    unsigned int get_address_element(unsigned int, unsigned int) const;

public:
    Matrix(unsigned int, unsigned int);
    Matrix(const Matrix &);
    Matrix &operator=(const Matrix &);
    ~Matrix();

    T &operator()(unsigned int, unsigned int);
    const T &operator()(unsigned int, unsigned int) const;

    template <typename U>
    friend std::ostream &operator<<(std::ostream &, const Matrix<U> &);
};

#endif