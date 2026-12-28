#include "matrix.hpp"

template <typename T>
Matrix<T>::Matrix(unsigned int row, unsigned int colom)
    : row(row), colom(colom), matrix(new T[row * colom]) {}

template <typename T>
Matrix<T>::Matrix(const Matrix &other_matrix)
{
    this->colom = other_matrix.colom;
    this->row = other_matrix.row;

    if (this->matrix)
        delete this->matrix;

    int num_elements = this->colom * this->row;
    this->matrix = new T[num_elements];

    for (int i = 0; i < num_elements; i++)
        this->matrix[i] = other_matrix.matrix[i];
}

template <typename T>
Matrix<T> &Matrix<T>::operator=(const Matrix &other_matrix)
{
    int num_elements = other_matrix.colom * other_matrix.row;

    if (num_elements != this->colom * this->row)
    {
        delete this->matrix;
        this->matrix = new T[num_elements];
    }

    for (int i = 0; i < num_elements; i++)
        this->matrix[i] = other_matrix.matrix[i];
}

template <typename T>
Matrix<T>::~Matrix()
{
    delete this->matrix;
}