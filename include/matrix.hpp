#ifndef MATRIX_HPP

#define MATRIX_HPP
#include <memory>

template <typename T>
class Matrix
{
private:
    T *matrix;
    unsigned int row;
    unsigned int colom;

public:
    Matrix(unsigned int, unsigned int);
    Matrix(const Matrix &);
    Matrix(const Matrix &&);
    ~Matrix();
};

#endif