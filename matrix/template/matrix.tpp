template <typename T>
unsigned int Matrix<T>::get_address_element(unsigned int index_row, unsigned int index_colom) const
{
    if (index_row >= this->row || index_colom >= this->colom)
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

    unsigned int num_elements = this->colom * this->row;
    this->matrix = new T[num_elements];

    for (unsigned int i = 0; i < num_elements; i++)
        this->matrix[i] = other_matrix.matrix[i];
}

template <typename T>
Matrix<T> &Matrix<T>::operator=(const Matrix &other_matrix)
{
    if (this == &other_matrix)
        return *this;

    unsigned int num_elements = other_matrix.colom * other_matrix.row;

    if (num_elements != this->colom * this->row)
    {
        delete[] this->matrix;
        this->matrix = new T[num_elements];
    }

    for (unsigned int i = 0; i < num_elements; i++)
        this->matrix[i] = other_matrix.matrix[i];

    this->colom = other_matrix.colom;
    this->row = other_matrix.row;

    return *this;
}

template <typename T>
Matrix<T>::~Matrix()
{
    delete[] this->matrix;
}

template <typename T>
T &Matrix<T>::operator()(unsigned int index_row, unsigned int index_colom)
{
    return this->matrix[get_address_element(index_row, index_colom)];
}

template <typename T>
const T &Matrix<T>::operator()(unsigned int index_row, unsigned int index_colom) const
{
    return this->matrix[get_address_element(index_row, index_colom)];
}

template <typename T>
template <typename U>
Matrix<std::common_type_t<T, U>> Matrix<T>::operator+(const Matrix<U> &other_matrix) const
{
    if (this->colom != other_matrix.colom || this->row != other_matrix.row)
        throw std::runtime_error("mismatch in dimensions");

    Matrix result(this->row, this->colom);

    unsigned int num_elements = this->row * this->colom;
    for (unsigned int i = 0; i < num_elements; i++)
        result.matrix[i] = this->matrix[i] + other_matrix.matrix[i];

    return result;
}

template <typename T>
template <typename U>
Matrix<T> &Matrix<T>::operator+=(const Matrix<U> &other_matrix)
{
    if (this->colom != other_matrix.colom || this->row != other_matrix.row)
        throw std::runtime_error("mismatch in dimensions");

    unsigned int num_elements = this->row * this->colom;
    for (unsigned int i = 0; i < num_elements; i++)
        this->matrix[i] += other_matrix.matrix[i];

    return *this;
}

template <typename T>
template <typename U>
Matrix<std::common_type_t<T, U>> Matrix<T>::operator-(const Matrix<U> &other_matrix) const
{
    if (this->colom != other_matrix.colom || this->row != other_matrix.row)
        throw std::runtime_error("mismatch in dimensions");

    Matrix result(this->row, this->colom);

    unsigned int num_elements = this->row * this->colom;
    for (unsigned int i = 0; i < num_elements; i++)
        result.matrix[i] = this->matrix[i] - other_matrix.matrix[i];

    return result;
}

template <typename T>
template <typename U>
Matrix<T> &Matrix<T>::operator-=(const Matrix<U> &other_matrix)
{
    if (this->colom != other_matrix.colom || this->row != other_matrix.row)
        throw std::runtime_error("mismatch in dimensions");

    unsigned int num_elements = this->row * this->colom;
    for (unsigned int i = 0; i < num_elements; i++)
        this->matrix[i] -= other_matrix.matrix[i];

    return *this;
}

template <typename T>
template <typename U, typename>
Matrix<std::common_type_t<T, U>> Matrix<T>::operator*(const U &scale) const
{
    unsigned int num_elements = this->colom * this->row;
    Matrix result(this->row, this->colom);
    for (unsigned int i = 0; i < num_elements; i++)
        result.matrix[i] = this->matrix[i] * scale;

    return result;
}

template <typename T>
template <typename U, typename>
Matrix<std::common_type_t<T, U>> &Matrix<T>::operator*=(const U &scale)
{
    return (*this) * scale;
}

template <typename T, typename U>
Matrix<std::enable_if_t<std::is_arithmetic<U>::value, std::common_type_t<T, U>>> operator*(const U &scale, const Matrix<T> &matrix)
{
    return matrix * scale;
}

template <typename T>
template <typename U>
Matrix<std::common_type_t<T, U>> Matrix<T>::operator*(const Matrix<U> &other_matrix) const
{
    if (this->colom != other_matrix.row)
        throw std::out_of_range("Index out of range");

    Matrix<std::common_type_t<T, U>> result(this->row, other_matrix.colom);

    unsigned int num_elements = result.colom * result.row;
    for (unsigned int k = 0; k < num_elements; k++)
    {
        unsigned int i = k / result.colom;
        unsigned int j = k % result.colom;

        std::common_type_t<T, U> sum_ij = 0;
        for (unsigned int m = 0; m < this->colom; m++)
        {
            sum_ij += (*this)(i, m) * other_matrix(m, j);
        }

        result.matrix[k] = sum_ij;
    }

    return result;
}

template <typename T>
std::ostream &operator<<(std::ostream &os, const Matrix<T> &matrix)
{
    for (unsigned int i = 0; i < matrix.row; i++)
    {
        for (unsigned int j = 0; j < matrix.colom; j++)
            os << matrix(i, j) << " ";

        os << "\n";
    }

    return os;
}