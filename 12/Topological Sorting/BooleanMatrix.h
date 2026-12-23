#pragma once

#include "BooleanVector.h"
#include "DynamicArray.h"

class BooleanMatrix
{
public:
    // конструкторы(по умолчанию, с параметрами(количество строк / столбцов и значения разрядов), 
    // конструктор из матрицы char, конструктор копирования);
    BooleanMatrix() = default;
    BooleanMatrix(const uint32_t numRows, const uint32_t numCols, const bool initialValue);
    BooleanMatrix(const char** Matrix, const uint32_t Rows);
    BooleanMatrix(const BooleanMatrix& Matrix);

    // деструктор;
    ~BooleanMatrix() = default;

    // получение числа строк и столбцов матрицы;
    uint32_t getRowsCount() const;
    uint32_t getColumnsCount() const;

    // обмен содержимого с другой матрицей(swap);
    BooleanMatrix& swap(BooleanMatrix& other);
    
    //ввод / вывод в консоль(потоковый);
    void outputToConsole() const;

    // вес матрицы(количество единичных компонент);
    uint32_t getWeight();

    // конъюнкция всех строк(возвращает булев вектор);
    BooleanVector getAllRowsConjunction() const;
    // дизъюнкция всех строк(возвращает булев вектор);
    BooleanVector getAllRowsDisjunction() const;
    // вес j - ой строки;
    uint32_t getRowWeight(uint32_t rowIndex) const;
    // инверсия в i - ой компоненты j - ой строки;
    void inversion(const uint32_t RowIndex, const uint32_t ColIndex);
    // инверсия k компонент j - ой строки, начиная с i - ой компоненты;
    void part_inversion(const uint32_t RowIndex, const uint32_t ColIndex, const uint32_t k);
    // установка в 0 / 1 i - ой компоненты j - ой строки;
    void setValue(const uint32_t RowIndex, const uint32_t ColIndex, const bool newValue);
    // установка в 0 / 1 k компонент j - ой строки, начиная с i - ой компоненты;
    void setValuePart(const uint32_t RowIndex, const uint32_t ColIndex, const uint32_t length, const bool newValue);

    // добавление вектора в матрицу (+=);
    BooleanMatrix& operator += (const BooleanVector& Vector);

    // присваивание(= );
    BooleanMatrix& operator = (const BooleanMatrix& other);

    // получение строки([]);
    BooleanVector& operator [] (const uint32_t rowIndex);
    const BooleanVector& operator [] (const uint32_t rowIndex) const;

    // построчное побитовое умножение(&, &=);
    BooleanMatrix& operator &= (const BooleanMatrix& other);
    BooleanMatrix operator & (const BooleanMatrix& other);

    // построчное побитовое сложение(| , |=);
    BooleanMatrix& operator |= (const BooleanMatrix& other);
    BooleanMatrix operator | (const BooleanMatrix& other);

    // построчное побитовое исключающее ИЛИ(^, ^=);
    BooleanMatrix& operator ^= (const BooleanMatrix& other);
    BooleanMatrix operator ^ (const BooleanMatrix& other);

    // построчная побитовая инверсия(~).
    BooleanMatrix& operator ~ ();
    


private:

    DynamicArray<BooleanVector> matrixData_;
};

std::ostream& operator << (std::ostream& outputStream, const BooleanMatrix Matrix);
std::istream& operator >> (std::istream& inputStream, BooleanMatrix& Matrix);