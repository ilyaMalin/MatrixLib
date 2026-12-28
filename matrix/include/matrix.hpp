#ifndef MATRIX_HPP

#define MATRIX_HPP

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
    Matrix &operator=(const Matrix &);
    ~Matrix();
};

#endif