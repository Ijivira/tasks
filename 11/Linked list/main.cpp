#include <random>
#include <iostream>
#include <fstream>

#include "LinkedList.h"

template<typename ItemType, typename PredicateType>
LinkedList<ItemType>::iterator findIf(LinkedList<ItemType>& list, PredicateType& predicate)
{
    for (typename LinkedList<ItemType>::iterator it = list.begin(); it != list.end(); it++)
    {
        if (predicate(*it))
            return it;
    }

    return list.end();
}

int main()
{
    
    std::random_device randomDevice;
    std::mt19937_64 generator(randomDevice());
    std::uniform_int_distribution<int> distribution(-25, 25);

    const uint32_t numValues = 10;

    int Array[numValues];

    for (uint32_t i = 0; i < numValues; i++)
    {
        int value = distribution(generator);
        Array[i] = value;
        //std::cout << value << std::endl;
    }

    LinkedList<int> testList1(Array, numValues);

    std::cout << "=====================" << std::endl;
    std::cout << testList1.getListSize() << std::endl;
    std::cout << "=====================" << std::endl;
    testList1.output();
    std::cout << std::endl;

    LinkedList<int> testList2(testList1);

    testList1.addToTail(6);
    testList1.addToHead(3);
    testList1.add_Key(3, 9);
    testList1.add_Position(3, 9);
    testList1.output();
    std::cout << std::endl;

    testList1.deleteHead();
    testList1.deleteTail();
    testList1.delete_Key(3);
    testList1.delete_Position(3);
    testList1.output();
    std::cout << std::endl;

    testList1.delete_Iterators(testList1.begin() + 1, testList1.begin() + 3);
    testList1.output();
    std::cout << std::endl;

    testList1[0] = 99;
    testList1.output();
    std::cout << std::endl;
    std::cout << testList1 << std::endl;


    LinkedList<int> testList3 = testList1 + testList2;
    testList3 += testList1;
    testList3.output();
    std::cout << std::endl << std::endl;


    std::cout << std::endl;
    testList1.swap(testList2);
    testList1.output();
    std::cout << std::endl;

    if (testList1 == testList1)
        std::cout << "equal" << std::endl;

    if (testList1 != testList2)
        std::cout << "not equal" << std::endl;

    testList1.sort();
    std::cout << testList1 << std::endl;
    std::cin >> testList1;
    std::cout << testList1 << std::endl;
    
   
    return 0;
}