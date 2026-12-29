#include "matrix.hpp"

template <typename T>
unsigned int Matrix<T>::get_address_element(unsigned int index_row, unsigned int index_colom) const
{
    if (index_row > this->row || index_row > this->colom)
        throw std::out_of_range("Index out of range");

    return index_row * this->colom + index_colom;
}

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

    return *this;
}

template <typename T>
Matrix<T>::~Matrix()
{
    delete this->matrix;
}

template <typename T>
T &Matrix<T>::operator()(unsigned int row, unsigned int colom)
{
    return this->matrix[get_address_element(row, colom)];
}

template <typename T>
const T &Matrix<T>::operator()(unsigned int, unsigned int) const
{
    return this->matrix[get_address_element(row, colom)];
}

template <typename T>
std::ostream &operator<<(std::ostream &os, const Matrix<T> &matrix)
{
    for (int i = 0; i < matrix.row; i++)
    {
        for (int j = 0; j < matrix.colom; j++)
            os << matrix(i, j) << " ";

        os << "\n";
    }

    return os;
}

template class Matrix<short>;
template class Matrix<unsigned short>;
template class Matrix<int>;
template class Matrix<unsigned int>;
template class Matrix<long>;
template class Matrix<unsigned long>;
template class Matrix<unsigned long long>;
template class Matrix<long long>;
template class Matrix<float>;
template class Matrix<double>;
template class Matrix<long double>;