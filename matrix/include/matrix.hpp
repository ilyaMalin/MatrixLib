#ifndef MATRIX_HPP

#define MATRIX_HPP
#include <iostream>
#include <exception>
#include <type_traits>

template <typename T>
class Matrix
{
private:
    T *matrix;
    unsigned int row;
    unsigned int colom;

    unsigned int get_address_element(unsigned int, unsigned int) const;

    using RawT = typename std::remove_cv<T>::type;

    static_assert(
        std::is_arithmetic<RawT>::value &&
            !std::is_same<RawT, bool>::value &&
            !std::is_same<RawT, char>::value &&
            !std::is_same<RawT, signed char>::value &&
            !std::is_same<RawT, unsigned char>::value &&
            !std::is_same<RawT, wchar_t>::value &&
            !std::is_same<RawT, char16_t>::value &&
            !std::is_same<RawT, char32_t>::value,
        "Matrix supports only numeric types");

public:
    Matrix(unsigned int, unsigned int);
    Matrix(const Matrix &);
    Matrix &operator=(const Matrix &);
    ~Matrix();

    T &operator()(unsigned int, unsigned int);
    const T &operator()(unsigned int, unsigned int) const;

    template <typename U>
    Matrix<std::common_type_t<T, U>> operator+(const Matrix<U> &) const;
    template <typename U>
    Matrix<T> &operator+=(const Matrix<U> &other_matrix);
    template <typename U>
    Matrix<std::common_type_t<T, U>> operator-(const Matrix<U> &) const;
    template <typename U>
    Matrix<T> &operator-=(const Matrix<U> &);
    template <typename U, typename = std::enable_if_t<std::is_arithmetic<U>::value>>
    Matrix<std::common_type_t<T, U>> operator*(const U &) const;
    template <typename U, typename = std::enable_if_t<std::is_arithmetic<U>::value>>
    Matrix<std::common_type_t<T, U>> &operator*=(const U &);
    template <typename R, typename U>
    friend Matrix<std::enable_if_t<std::is_arithmetic<U>::value, std::common_type_t<R, U>>> operator*(const U &, const Matrix<R> &);
    template <typename U>
    Matrix<std::common_type_t<T, U>> operator*(const Matrix<U> &) const;

    template <typename U>
    friend std::ostream &operator<<(std::ostream &, const Matrix<U> &);
};

#include "matrix.tpp"

#endif