#include "BooleanMatrix.h"
#include <stdint.h>

#include <iostream>
// конструкторы(по умолчанию, с параметрами(количество строк / столбцов и значения разрядов), 
// конструктор из матрицы char, конструктор копирования);
BooleanMatrix::BooleanMatrix(const uint32_t numRows, const uint32_t numCols, const bool initialValue)
{
    for (uint32_t rowIndex = 0; rowIndex < numRows; rowIndex++)
    {
        matrixData_ += BooleanVector(numCols, initialValue);
    }
}

BooleanMatrix::BooleanMatrix(const char** Matrix, const uint32_t Rows)
{
    int rowIndex = 0;
    while (rowIndex < Rows)
    {
        matrixData_ += BooleanVector(Matrix[rowIndex]);
        rowIndex++;
    }
}

BooleanMatrix::BooleanMatrix(const BooleanMatrix& Matrix)
{
        matrixData_ = Matrix.matrixData_;
}

// получение числа строк и столбцов матрицы;
uint32_t BooleanMatrix::getRowsCount() const
{
    return matrixData_.get_length();
}

uint32_t BooleanMatrix::getColumnsCount() const
{
    if (matrixData_.get_length() == 0) return 0;

    return matrixData_[0].getBitsCount();
}

// обмен содержимого с другой матрицей(swap);
BooleanMatrix& BooleanMatrix::swap(BooleanMatrix& other)
{
    matrixData_.swap(other.matrixData_);
    return *this;
}

//ввод / вывод в консоль(потоковый);
void BooleanMatrix::outputToConsole() const
{
    matrixData_.output();
    std::cout << std::endl;
}

std::ostream& operator << (std::ostream& outputStream, const BooleanMatrix Matrix)
{
    int Rows = Matrix.getRowsCount();

    for (int index = 0; index < Rows; index++)
    {
        outputStream << Matrix[index]<< std::endl;
    }
    return outputStream;
}

std::istream& operator >> (std::istream& inputStream, BooleanMatrix& Matrix) 
{
    std::cout << "row count?" << std::endl;
    uint32_t Rows;
    std::cin >> Rows;

    BooleanVector booleanVector;

    for (int index = 0; index < Rows; index++)
    {
        if (Matrix.getColumnsCount() != 0) std::cout << "length of the vector should be " << Matrix.getColumnsCount() << std::endl;
        std::cin >> booleanVector;
        Matrix += booleanVector;
    }
    return inputStream;
}
// добавление вектора в матрицу (+=);
BooleanMatrix& BooleanMatrix::operator += (const BooleanVector& Vector)
{
    matrixData_ += Vector;
    return *this;
}
// присваивание(= );
BooleanMatrix& BooleanMatrix::operator = (const BooleanMatrix& other)
{
    matrixData_ = other.matrixData_;
    return *this;
}

// получение строки([]);
BooleanVector& BooleanMatrix::operator[](const uint32_t rowIndex)
{
    return matrixData_[rowIndex];
}

const BooleanVector& BooleanMatrix::operator[](const uint32_t rowIndex) const
{
    return matrixData_[rowIndex];
}

// построчное побитовое умножение(&, &=);
BooleanMatrix& BooleanMatrix::operator &= (const BooleanMatrix& other)
{
    int Rows = getRowsCount();
    if (Rows == other.getRowsCount())
    {
        for (int index = 0; index < Rows; index++)
        {
            matrixData_[index] &= other.matrixData_[index];
        }
        return *this;
    }
    else
        std::cout << "Error. Different number of rows." << std::endl;
}

BooleanMatrix BooleanMatrix::operator & (const BooleanMatrix& other)
{
    BooleanMatrix NewMatrix(*this);
    NewMatrix &= other;
    return NewMatrix;
}

// построчное побитовое сложение(| , |=);
BooleanMatrix& BooleanMatrix::operator |= (const BooleanMatrix& other)
{
    int Rows = getRowsCount();
    if (Rows == other.getRowsCount())
    {
        for (int index = 0; index < Rows; index++)
        {
            matrixData_[index] |= other.matrixData_[index];
        }
        return *this;
    }
    else
        std::cout << "Error. Different number of rows." << std::endl;
}

BooleanMatrix BooleanMatrix::operator | (const BooleanMatrix& other)
{
    BooleanMatrix NewMatrix(*this);
    NewMatrix |= other;
    return NewMatrix;
}

// построчное побитовое исключающее ИЛИ(^, ^=);
BooleanMatrix& BooleanMatrix::operator ^= (const BooleanMatrix& other)
{
    int Rows = getRowsCount();
    if (Rows == other.getRowsCount())
    {
        for (int index = 0; index < Rows; index++)
        {
            matrixData_[index] ^= other.matrixData_[index];
        }
        return *this;
    }
    else
        std::cout << "Error. Different number of rows." << std::endl;
}

BooleanMatrix BooleanMatrix::operator ^ (const BooleanMatrix& other)
{
    BooleanMatrix NewMatrix(*this);
    NewMatrix ^= other;
    return NewMatrix;
}

// построчная побитовая инверсия(~).
BooleanMatrix& BooleanMatrix::operator ~ ()
{
    for (int index = 0; index < getRowsCount(); index++)
    {
        matrixData_[index]= ~matrixData_[index];
    }
    return *this;
}

// вес матрицы(количество единичных компонент);
uint32_t BooleanMatrix::getWeight()
{
    uint32_t weight = 0;

    for (uint32_t rowIndex = 0; rowIndex < matrixData_.get_length(); rowIndex++)
    {
        weight += matrixData_[rowIndex].weight();
    }

    return weight;
}

// конъюнкция всех строк(возвращает булев вектор);
BooleanVector BooleanMatrix::getAllRowsConjunction() const
{
    if (matrixData_.get_length() == 0) return BooleanVector();

    BooleanVector result = matrixData_[0];

    for (uint32_t i = 1; i < matrixData_.get_length(); i++)
    {
        result &= matrixData_[i];
    }

    return result;
}

// дизъюнкция всех строк(возвращает булев вектор);
BooleanVector BooleanMatrix::getAllRowsDisjunction() const
{
    if (matrixData_.get_length() == 0) return BooleanVector();

    BooleanVector result = matrixData_[0];

    for (uint32_t i = 1; i < matrixData_.get_length(); i++)
    {
        result |= matrixData_[i];
    }

    return result;
}

// вес j - ой строки;
uint32_t BooleanMatrix::getRowWeight(uint32_t rowIndex) const
{
    return matrixData_[rowIndex].weight();
}

// инверсия в i - ой компоненты j - ой строки;
void BooleanMatrix::inversion(const uint32_t RowIndex, const uint32_t ColIndex)
{
    matrixData_[RowIndex].inversion(ColIndex);
}

// инверсия k компонент j - ой строки, начиная с i - ой компоненты;
void BooleanMatrix::part_inversion(const uint32_t RowIndex, const uint32_t ColIndex, const uint32_t k)
{
    matrixData_[RowIndex].part_inversion(ColIndex, k);
}

// установка в 0 / 1 i - ой компоненты j - ой строки;
void BooleanMatrix::setValue(const uint32_t RowIndex, const uint32_t ColIndex, const bool newValue)
{
    matrixData_[RowIndex].setValue(ColIndex, newValue);
}

// установка в 0 / 1 k компонент j - ой строки, начиная с i - ой компоненты;
void BooleanMatrix::setValuePart(const uint32_t RowIndex, const uint32_t ColIndex, const uint32_t length, const bool newValue)
{
    matrixData_[RowIndex].setValuePart(ColIndex, length, newValue);
}
