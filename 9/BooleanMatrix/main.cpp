#include <fstream>
#include "BooleanMatrix.h"

int main()
{
    // конструкторы(по умолчанию, с параметрами(количество строк / столбцов и значения разрядов), 
    // конструктор из матрицы char, конструктор копирования);
    BooleanMatrix testMatrix1(10, 10, false);
    BooleanMatrix testMatrix2;
    BooleanMatrix testMatrix3 (testMatrix1);

    const char** Matrix1 = new const char*[3];
    Matrix1[0] = "1100000011101111";
    Matrix1[1] = "0011000011111011";
    Matrix1[2] = "0010010011100110";

    const char** Matrix2 = new const char* [3];
    Matrix2[0] = "0000111011100011";
    Matrix2[1] = "0000000011001011";
    Matrix2[2] = "1110010011100110";

    BooleanMatrix testMatrix4(Matrix1, 3);
    BooleanMatrix testMatrix5(Matrix2, 3);

    //вывод в консоль(потоковый);
    testMatrix1.outputToConsole();
    std::cout << testMatrix3 << std::endl;
    std::cout << testMatrix4 << std::endl;

    // получение числа строк и столбцов матрицы;
    std::cout << testMatrix3.getRowsCount() << std::endl;
    std::cout << testMatrix4.getColumnsCount() << std::endl;

    // обмен содержимого с другой матрицей(swap);
    testMatrix3.swap(testMatrix1);
    std::cout << testMatrix3 << std::endl;
    std::cout << testMatrix4 << std::endl;
    testMatrix3.swap(testMatrix1);
    // ввод с консоли
    //std::cin >> testMatrix2;
    //std::cout << testMatrix2 << std::endl;

    // вес матрицы(количество единичных компонент);
    std::cout << testMatrix3.getWeight() << std::endl;
 
    // конъюнкция всех строк(возвращает булев вектор);
    std::cout << testMatrix3 << std::endl;
    std::cout << testMatrix3.getAllRowsConjunction() << std::endl;

    // дизъюнкция всех строк(возвращает булев вектор);
    std::cout << std::endl << testMatrix3 << std::endl;
    std::cout << testMatrix3.getAllRowsDisjunction() << std::endl;

    // вес j - ой строки;
    std::cout << std::endl << testMatrix3 << std::endl;
    std::cout << testMatrix3.getRowWeight(2) << std::endl;

    // инверсия в i - ой компоненты j - ой строки;
    std::cout << std::endl << testMatrix3 << std::endl;
    testMatrix3.inversion(0, 0);
    std::cout << testMatrix3 << std::endl;

    // инверсия k компонент j - ой строки, начиная с i - ой компоненты;
    std::cout << std::endl << testMatrix3 << std::endl;
    testMatrix3.part_inversion(1, 2, 3);
    std::cout << testMatrix3 << std::endl;

    // установка в 0 / 1 i - ой компоненты j - ой строки;
    std::cout << std::endl << testMatrix3 << std::endl;
    testMatrix3.setValue(1, 1, 1);
    std::cout << testMatrix3 << std::endl;
    // установка в 0 / 1 k компонент j - ой строки, начиная с i - ой компоненты;
    std::cout << std::endl << testMatrix3 << std::endl;
    testMatrix3.setValuePart(1, 1, 3, 1);
    std::cout << testMatrix3 << std::endl;

    
    // присваивание(= );
    testMatrix2 = testMatrix3;
    std::cout << testMatrix2 << std::endl;
    
    // получение строки([]);
    std::cout << testMatrix2[2] << std::endl;

    // построчное побитовое умножение(&, &=);
    std::cout << std::endl << testMatrix4 << std::endl;
    std::cout << std::endl << testMatrix5 << std::endl;
    BooleanMatrix testMatrix6 = testMatrix4 & testMatrix5;
    std::cout << std::endl << testMatrix6 << std::endl;

    // построчное побитовое сложение(| , |=);
    std::cout << std::endl << testMatrix4 << std::endl;
    std::cout << std::endl << testMatrix5 << std::endl;
    testMatrix6 = testMatrix4 | testMatrix5;
    std::cout << std::endl << testMatrix6 << std::endl;

    // построчное побитовое исключающее ИЛИ(^, ^=);
    std::cout << std::endl << testMatrix4 << std::endl;
    std::cout << std::endl << testMatrix5 << std::endl;
    testMatrix6 = testMatrix4 ^ testMatrix5;
    std::cout << std::endl << testMatrix6 << std::endl;

    // построчная побитовая инверсия(~).
    std::cout << std::endl << ~testMatrix1 << std::endl;


    return 0;
}