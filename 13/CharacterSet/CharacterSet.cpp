#include "CharacterSet.h"
#include <string>

// конструкторы(по умолчанию, из массива char, конструктор копирования);
CharacterSet::CharacterSet() : BooleanVector(NUM_CHARS, false) {}
CharacterSet::CharacterSet(const char* string) : BooleanVector(NUM_CHARS, false)
{
    size_t length = strlen(string);
    for (size_t i = 0; i < length; i++){
        char ch = string[i];
        BooleanVector::operator[](uint32_t(ch)) = true;
    }
}
CharacterSet::CharacterSet(CharacterSet& Other) : BooleanVector(Other) {}

// ввод / вывод в консоль(потоковый, а также динамически полиморфный);
void CharacterSet::outputToConsole() const
{
    std::cout << "{ ";
    for (uint32_t i = 0; i < NUM_CHARS; i++)
    {
        if (BooleanVector::operator[](i))
        {
            std::cout << "'" << char(i) << "'" << " ";
        }
    }
    std::cout << "}" << std::endl;
}

CharacterSet& CharacterSet::inputFromConsole()
{
    std::cin >> *this;
    return *this;
}

std::istream& operator>>(std::istream& inputStream, CharacterSet& Set)
{
    std::string str;
    std::cin >> str;
    size_t N = str.length();
    for (size_t i = 0; i < N; i++) {
        Set += str[i];
    }
    return inputStream;
}
std::ostream& operator <<(std::ostream& outputStream, CharacterSet& Set)
{
    for (uint32_t bitIndex = 0; bitIndex < Set.getBitsCount(); bitIndex++)
    {
        if (Set[bitIndex] == true)
            outputStream << "'" << char(bitIndex) << "'" << " ";
    }

    return outputStream;
}

// проверка наличия элемента в множестве;
bool CharacterSet::find(char element) const
{
    if (BooleanVector::operator[](uint32_t(element)) == 1) return true;
    else return false;
}
// поиск максимального / минимального элемента множества;
char CharacterSet::findMin() const
{
    if (getCardinality() != 0) {
        uint32_t i = 0;
        while (i < NUM_CHARS && BooleanVector::operator[](i) != 1)
        {
            i++;
        }
        return i--;
    }
    else return 0;
}
char CharacterSet::findMax() const
{
    if (getCardinality() != 0) {
        uint32_t i = NUM_CHARS-1;
        while (i >= 0 && BooleanVector::operator[](i) != 1)
        {
            i--;
        }
        return i++;
    }
    else return 0;
}
// получение мощности множества;
uint32_t CharacterSet::getCardinality() const
{
    return BooleanVector::weight();
}
// присваивание(= );
CharacterSet& CharacterSet::operator = (CharacterSet& Other)
{
    for (size_t i = 0; i < NUM_CHARS; i++) {
        
        BooleanVector::operator[](i) = (bool)Other[i];
    }
    return *this;
}
CharacterSet& CharacterSet::operator = (const char* str)
{
    for (size_t i = 0; i < NUM_CHARS; i++) {
        BooleanVector::operator[](i) = false;
    }
    size_t length = strlen(str);
    for (size_t i = 0; i < length; i++) {
        char ch = str[i];
        BooleanVector::operator[](uint32_t(ch)) = true;
    }
    return *this;
}

// сравнение(== , != );
bool CharacterSet::operator == (CharacterSet& Other)
{
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if (Other[i] != BooleanVector::operator[](i)) return false;
    }
    return true;
}
bool CharacterSet::operator != (CharacterSet& Other)
{
    return !CharacterSet::operator == (Other);
}

// объединение множеств(| , |=);
CharacterSet& CharacterSet::operator | (CharacterSet& Other)
{
    CharacterSet copy(*this);
    copy |= Other;
    return copy;
}
CharacterSet& CharacterSet::operator |= (CharacterSet& Other)
{
    this->BooleanVector::operator |= (Other);
    return *this;
}
// пересечение множеств(&, &=);
CharacterSet& CharacterSet::operator & (CharacterSet& Other)
{
    CharacterSet copy(*this);
    copy &= Other;
    return copy;
}
CharacterSet& CharacterSet::operator &= (CharacterSet& Other)
{
    this->BooleanVector::operator &= (Other);
    return *this;
}
// разность множеств(/ , /=);
CharacterSet& CharacterSet::operator / (CharacterSet& Other)
{
    CharacterSet copy(*this);
    copy /= Other;
    return copy;
}
CharacterSet& CharacterSet::operator /= (CharacterSet& Other)
{
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if (Other[i] == 1) BooleanVector::operator[](i) = false;
    }
    return *this;
}

// получение дополнения(~, множество, состоящее из элементов, которые не входят в исходное множество);
CharacterSet& CharacterSet::operator ~()
{
    this -> complete_inversion();
    return *this;
}

// добавление элемента к множеству(+, +=);
CharacterSet CharacterSet::operator+(const char symbol)
{
    CharacterSet copy(*this);
    copy.BooleanVector::operator[](uint32_t(symbol)) = true;
    return copy;
}
CharacterSet& CharacterSet::operator+=(const char symbol)
{
    BooleanVector::operator[](uint32_t(symbol)) = true;
    return *this;
}
// удаление элемента из множества(-, -=);
CharacterSet CharacterSet::operator-(const char symbol)
{
    CharacterSet copy(*this);
    copy.BooleanVector::operator[](uint32_t(symbol)) = false;
    return copy;
}
CharacterSet& CharacterSet::operator-=(const char symbol)
{
    BooleanVector::operator[](uint32_t(symbol)) = false;
    return *this;
}