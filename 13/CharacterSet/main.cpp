#include <iostream>

#include "CharacterSet.h"

int main()
{
    CharacterSet testSet1;
    CharacterSet testSet2("Test character set 1.");
    CharacterSet testSet3("the quick brown fox jumps over the lazy dog");
    CharacterSet testSet4 = testSet1 + 'a';
    CharacterSet testSet5(testSet2);
    ((testSet5 += 'a') += 'b') += 'c';

    std::cout << testSet1 << std::endl;
    testSet1.outputToConsole();
    std::cout << std::endl;
    std::cout << testSet1.getCardinality() << std::endl;
    std::cout << testSet2 << std::endl;
    testSet2.outputToConsole();
    std::cout << std::endl;
    std::cout << testSet2.getCardinality() << std::endl;
    std::cout << testSet3 << std::endl;
    testSet3.outputToConsole();
    std::cout << std::endl;
    std::cout << testSet3.getCardinality() << std::endl;
    std::cout << testSet4 << std::endl;
    testSet4.outputToConsole();
    std::cout << std::endl;
    std::cout << testSet4.getCardinality() << std::endl;

    std::cout << testSet5 << std::endl;
    testSet5.outputToConsole();

    std::cout << std::endl;
    std::cout << testSet5.getCardinality() << std::endl;

    std::cout << std::endl;
    if (testSet2.find('w')) { std::cout << "YES" << std::endl; }
    else { std::cout << "NO" << std::endl; };

    CharacterSet testSet6("qaz");
    testSet6.outputToConsole();
    std::cout << std::endl;

    std::cout << testSet6.findMax() << std::endl;
    testSet6 -= 'a';
    testSet6.outputToConsole();
    std::cout << std::endl;

    testSet6 = testSet3;
    testSet6.outputToConsole();
    std::cout << std::endl;

    std::cout << testSet6.getCardinality() << std::endl;
    testSet6 = ~testSet6;
    std::cout << testSet6.getCardinality() << std::endl << std::endl;

    
    testSet3.outputToConsole(); std::cout << std::endl;
    std::cout << testSet3.getCardinality() << std::endl;
    testSet3 |= testSet2;
    testSet3.outputToConsole(); std::cout << std::endl;
    std::cout << testSet3.getCardinality() << std::endl;

    std::cout << std::endl;
    if (testSet3 == testSet2) { std::cout << "YES" << std::endl; }
    else { std::cout << "NO" << std::endl; };
    /*
    std::cout << testSet1 << std::endl;
    std::cin >> testSet1;
    std::cout << testSet1 << std::endl;
    */
    testSet1 = "abcdefg";
    std::cout << testSet1 << std::endl;

    BooleanVector *ptrVector;
    CharacterSet* pSet2;
    pSet2 = &testSet2;
    ptrVector = pSet2;

    ptrVector->outputToConsole();
    ptrVector->inputFromConsole();
    ptrVector->outputToConsole();
}