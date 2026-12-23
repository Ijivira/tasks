#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include "BooleanMatrix.h"

int main()
{
    // Вектор решений
    std::vector<int> Answer;

    // Определяем размер матрицы
    int max_element = 0;

    std::fstream graphFile("graph.txt", std::ios::in);
    int a, b;
    graphFile >> a;

    while (a != 0){
        if (a > max_element) max_element = a;
        graphFile >> a;
    }

    // Заполнение матрицы стоимости
    BooleanMatrix M(max_element, max_element, 0);

    graphFile.seekg(0, std::ios::beg);
    graphFile >> a >> b;
    while (a != 0){
        M[a-1][b-1] = 1;
        graphFile >> a >> b;
    }

    // Вывод матрицы стоимости
    std::cout << M <<std::endl;

    // Ищем 0 столбцы 
    BooleanVector v0(max_element, 0); // хранитель обработанных вершин
    BooleanVector v1(max_element, 0);; 

    while (Answer.size() < max_element - 1) {
        v1 = M.getAllRowsDisjunction() ^ v0;  // дизъюнкция строк + уже обработанные
        for (int i = 0; i < max_element; i++) {
            if (v1[i] == 0) {
                Answer.push_back(i + 1); // записываем ответ 
                M.setValuePart(i, 0, max_element - 1, 0); // обнуляем строки
            }
        }
        v0 ^= ~v1; // добавляем уже обработанные
    }

    for (int i = 0; i < Answer.size(); i++)
        std::cout << Answer[i] << " ";
    std::cout << std::endl;

    return 0;
}