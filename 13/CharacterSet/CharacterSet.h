#pragma once
#include "BooleanVector.h"

class CharacterSet : public BooleanVector
{
public:
    // конструкторы(по умолчанию, из массива char, конструктор копирования);
    CharacterSet();
    CharacterSet(const char* string);
    CharacterSet(CharacterSet& Other);

    // деструктор;
    ~CharacterSet()=default;

    // ввод / вывод в консоль(потоковый, а также динамически полиморфный);
    CharacterSet& inputFromConsole();
    void outputToConsole() const;

    // проверка наличия элемента в множестве;
    bool find(char element) const;
    // поиск максимального / минимального элемента множества;
    char findMin() const;
    char findMax() const;
    // получение мощности множества;
    uint32_t getCardinality() const;
    // присваивание(= );
    CharacterSet& operator =(CharacterSet& Other);
    CharacterSet& operator = (const char* str);
    // сравнение(== , != );
    bool operator == (CharacterSet& Other);
    bool operator != (CharacterSet& Other);
    // объединение множеств(| , |=);
    CharacterSet& operator | (CharacterSet& Other);
    CharacterSet& operator |= (CharacterSet& Other);
    // пересечение множеств(&, &=);
    CharacterSet& operator & (CharacterSet& Other);
    CharacterSet& operator &= (CharacterSet& Other);
    // разность множеств(/ , /=);
    CharacterSet& operator / (CharacterSet& Other);
    CharacterSet& operator /= (CharacterSet& Other);
    // получение дополнения(~, множество, состоящее из элементов, которые не входят в исходное множество);
    CharacterSet& operator ~();
    // добавление элемента к множеству(+, +=);
    CharacterSet operator+(const char symbol);
    CharacterSet& operator+=(const char symbol);
    // удаление элемента из множества(-, -=);
    CharacterSet operator-(const char symbol);
    CharacterSet& operator-=(const char symbol);
private:
    static const uint32_t NUM_CHARS = 256;
};

std::istream& operator>>(std::istream& inputStream, CharacterSet& Set);
std::ostream& operator<<(std::ostream& outputStream, CharacterSet& Set);