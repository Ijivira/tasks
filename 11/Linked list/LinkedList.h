#pragma once
#pragma

#include <stdint.h>

template<typename ItemType>
class LinkedList
{
public:
    class ListNode;

    template<typename IteratorType>
    class TemplateIterator;

    using iterator = TemplateIterator<ItemType>;
    using const_iterator = TemplateIterator<const ItemType>;

    // конструкторы(по умолчанию, конструктор из обычного массива, конструктор копирования);
    LinkedList() = default;
    LinkedList(ItemType* Array, uint32_t length);
    LinkedList(LinkedList<ItemType>& otherList);

    // деструктор;
    ~LinkedList();

    // получение размера списка;
    uint32_t getListSize() const;

    // обмен содержимого с другим списком(swap);
    void swap(LinkedList<ItemType>& otherList);

    // ввод / вывод в консоль(потоковый);
    void output() const;

    // получение итераторов на начало / конец списка(методы должны называться begin и end;
    iterator begin();
    iterator end();
    const_iterator cbegin() const;
    const_iterator cend() const;

    // поиск элемента по ключу(возвращает указатель / итератор на элемент или nullptr, если элемента нет в списке);
    iterator find(const ItemType& element);

    // добавление элемента(в голову, хвост, на позицию, после ключа(после первого вхождения), по итератору);
    void addToHead(const ItemType& data);
    void addToTail(const ItemType& data);
    void add_Position(uint32_t position, const ItemType& data);
    void add_Key(ItemType element, const ItemType& data);
    void add_Iterator(iterator it, const ItemType& data);
    
    // удаление элемента(из головы, хвоста, позиции, по ключу(первое вхождение), по итератору);
    void deleteHead();
    void deleteTail();
    void delete_Position(uint32_t position);
    void delete_Key(ItemType element);
    void delete_Iterator(iterator it);

    // удаление диапазона элементов с помощью итераторов;
    void delete_Iterators(iterator it_begin, iterator it_end);
    // поиск максимального / минимального элемента;
    iterator findMin();
    iterator findMin(iterator it_begin, iterator it_end);

    iterator findMax();
    // isEmpty() - возвращает true, если список пуст;
    bool isEmpty();
    // очистка списка;
    void clean();
    // сортировка списка;
    void sort();

    // присваивание(= );
    LinkedList<ItemType>& operator =(LinkedList<ItemType>& const otherList);
    
    // получение ссылки на ключ элемента([])
    ItemType& operator [] (uint32_t number);
    // сравнение(== , != );
    bool operator ==(LinkedList<ItemType>& const otherList);
    bool operator !=(LinkedList<ItemType>& const otherList);
    
    // сложение(конкатенация) списков(+, +=).
    LinkedList<ItemType>& operator += (LinkedList<ItemType>& const otherList);
    LinkedList<ItemType> operator + (LinkedList<ItemType>& const otherList);

    ListNode* getHead() const;
private:

    ListNode* head_ = nullptr, * tail_ = nullptr;
    uint32_t size_ = 0;
};

template <typename ItemType>
std::ostream& operator << (std::ostream& outputStream, LinkedList<ItemType>& List);

template <typename ItemType>
std::istream& operator >> (std::istream& inputStream, LinkedList<ItemType>& List);

//**************************************************************************************************//
//                                               УЗЕЛ                                               //
//**************************************************************************************************//
template <typename ItemType>
class LinkedList <ItemType>::ListNode
{
public:
    ListNode() = default;
    ListNode(const ItemType& data, ListNode* const next = nullptr, ListNode* const prev = nullptr);
    
    ~ListNode() = default;

    ItemType& getData();

    const ItemType& getData() const;
    void setData(const ItemType& data);

    ListNode* getLinkToNext() const;
    void setLinkToNext(ListNode* const next);

    ListNode* getLinkToPrev() const;
    void setLinkToPrev(ListNode* const prev);

private:

    ItemType data_ = ItemType();
    ListNode* next_ = nullptr, * prev_ = nullptr;
};

//**************************************************************************************************//
//                                               ИТЕРАТОР                                           //
//**************************************************************************************************//
template<typename ItemType>
template<typename IteratorType>
class LinkedList<ItemType>::TemplateIterator
{
public:

    TemplateIterator() = default;
    TemplateIterator(ListNode* currentNode);
    TemplateIterator(const TemplateIterator& other) = default;
    ListNode* getNode();
    bool operator!=(TemplateIterator other);
    bool operator==(TemplateIterator other);
    TemplateIterator& operator ++ ();
    TemplateIterator operator ++ (int);
    TemplateIterator& operator -- ();
    TemplateIterator operator -- (int);
    TemplateIterator operator + (int N);
    TemplateIterator& operator += (int N);
    TemplateIterator operator - (int N);
    TemplateIterator& operator -= (int N);
    IteratorType& operator*();

private:

    ListNode* currentNode_ = nullptr;
};

//**********************************************************************************//
//                                       СПИСОК                                     //
//**********************************************************************************//

// конструкторы(по умолчанию, конструктор из обычного массива, конструктор копирования);
template<typename ItemType>
LinkedList<ItemType>::LinkedList(LinkedList<ItemType>& otherList)
{
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;

    for (LinkedList<ItemType>::iterator it = otherList.begin(); it != otherList.end(); it++)
    {
        addToTail(it.getNode()->getData());
    }
   
}
template<typename ItemType>
LinkedList<ItemType>::LinkedList(ItemType* Array, uint32_t length)
{
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;

    for (uint32_t i = 0; i < length; i++)
    {
        addToTail(Array[i]);
    }
}
template<typename ItemType>
LinkedList<ItemType>::~LinkedList()
{
    clean();
}

// получение размера списка;
template<typename ItemType>
uint32_t LinkedList<ItemType>::getListSize() const { return size_;}

// обмен содержимого с другим списком(swap);
template<typename ItemType>
void LinkedList<ItemType>::swap(LinkedList<ItemType>& otherList)
{
    LinkedList<ItemType> NewList(*this);
    *this = otherList;
    otherList = NewList;
}

// ввод / вывод в консоль(потоковый);
template<typename ItemType>
void LinkedList<ItemType>::output() const
{
    ListNode* currentNode = head_;

    while (currentNode != nullptr)
    {
        std::cout << currentNode->getData() << " ";
        currentNode = currentNode->getLinkToNext();
    }
}

template<typename ItemType>
std::ostream& operator << (std::ostream& outputStream, LinkedList<ItemType>& List)
{
    int Size = List.getListSize();

    outputStream << "[";

    for (uint32_t index = 0; index < Size; index++)
    {
        outputStream << List[index];

        if (index < Size - 1) outputStream << ", ";
    }

    outputStream << "]";
    return outputStream;
}

template<typename ItemType>
std::istream& operator >> (std::istream& inputStream, LinkedList<ItemType>& List)
{
    int element;
    inputStream >> element;

    List.addToTail(element);

    return inputStream;
}

// поиск элемента по ключу(возвращает указатель / итератор на элемент или nullptr, если элемента нет в списке);
template<typename ItemType>
LinkedList<ItemType>::iterator LinkedList<ItemType>::find(const ItemType& element)
{
    for (LinkedList<ItemType>::iterator it = begin(); it != end(); it++)
    {
        if (*it == element)
            return it;
    }
    return end();
}

// добавление элемента(в голову, хвост, на позицию, после ключа(после первого вхождения), по итератору);
template<typename ItemType>
void LinkedList<ItemType>::addToHead(const ItemType& data)
{
    ListNode* newNode = new ListNode(data);

    newNode->setLinkToNext(head_);

    if (head_)
    {
        head_->setLinkToPrev(newNode);
    }

    head_ = newNode;

    if (!tail_)
    {
        tail_ = newNode;
    }

    size_++;
}

template<typename ItemType>
void LinkedList<ItemType>::addToTail(const ItemType& data)
{
    ListNode* newNode = new ListNode(data);

    newNode->setLinkToPrev(tail_);

    if (tail_)
    {
        tail_->setLinkToNext(newNode);
    }

    tail_ = newNode;

    if (!head_)
    {
        head_ = newNode;
    }

    size_++;
}

template<typename ItemType>
void LinkedList<ItemType>::add_Position(uint32_t position, const ItemType& data)
{
    if (position < getListSize())
    {
        add_Iterator(begin() + position, data);
    }

}

template<typename ItemType>
void LinkedList<ItemType>::add_Key(ItemType element, const ItemType& data) 
{
    LinkedList<ItemType>::iterator it = find(element);
    add_Iterator(it, data);
}

template<typename ItemType>
void LinkedList<ItemType>::add_Iterator(LinkedList<ItemType>::iterator it, const ItemType& data)
{
    ListNode* newNode = new ListNode(data);
    if ((it + 1).getNode())
    {
        newNode->setLinkToNext((it + 1).getNode());
        (it + 1).getNode()->setLinkToPrev(newNode);
    }

    newNode->setLinkToPrev(it.getNode());
    it.getNode()->setLinkToNext(newNode);
    size_++;
}

// удаление элемента(из головы, хвоста, позиции, по ключу(первое вхождение), по итератору);
template<typename ItemType>
void LinkedList<ItemType>::deleteHead()
{
    ListNode* new_head = head_->getLinkToNext();
    new_head -> setLinkToPrev(nullptr);
    delete head_;
    head_ = new_head;
    size_--;
}

template<typename ItemType>
void LinkedList<ItemType>::deleteTail()
{
    ListNode* new_tail = tail_->getLinkToPrev();
    new_tail->setLinkToNext(nullptr);
    delete tail_;
    tail_ = new_tail;
    size_--;
}

template<typename ItemType>
void LinkedList<ItemType>::delete_Position(uint32_t position)
{
    if (position < getListSize())
    {
        delete_Iterator(begin() + position);
    }
}

template<typename ItemType>
void LinkedList<ItemType>::delete_Key(ItemType element)
{
    LinkedList<ItemType>::iterator it = find(element);
    if (it.getNode())
    {
        delete_Iterator(it);
    }
}

template<typename ItemType>
void LinkedList<ItemType>::delete_Iterator(LinkedList<ItemType>::iterator it)
{
    if (it.getNode()->getLinkToPrev() && it.getNode()->getLinkToNext())
    {
        (it + 1).getNode()->setLinkToPrev((it - 1).getNode());
        (it - 1).getNode()->setLinkToNext((it + 1).getNode());
        delete it.getNode();
        size_--;
    }
    else if (!it.getNode()->getLinkToPrev())
    {
        deleteHead();
    }
    else if (!it.getNode()->getLinkToNext())
    {
        deleteTail();
    }
}

// удаление диапазона элементов с помощью итераторов;
template<typename ItemType>
void LinkedList<ItemType>::delete_Iterators(LinkedList<ItemType>::iterator it_begin, LinkedList<ItemType>::iterator it_end)
{
    if (it_begin.getNode()->getLinkToPrev() && it_end.getNode()->getLinkToNext())
    {
        (it_end + 1).getNode()->setLinkToPrev((it_begin - 1).getNode());
        (it_begin - 1).getNode()->setLinkToNext((it_end + 1).getNode());
    }
    else if (!it_begin.getNode()->getLinkToPrev())
    {
        (it_end + 1).getNode()->setLinkToPrev(nullptr);
    }
    else if (!it_end.getNode()->getLinkToNext())
    {
        (it_begin - 1).getNode()->setLinkToNext(nullptr);
    }

    LinkedList<ItemType>::iterator it = it_begin;
    for (LinkedList<ItemType>::iterator next = (it_begin + 1); it != it_end; it = next, next++)
    {
        delete it.getNode();
        size_--;
    }
    delete it.getNode();
    size_--;
}

// поиск максимального / минимального элемента;
template<typename ItemType>
LinkedList<ItemType>::iterator LinkedList<ItemType>::findMin()
{
    ItemType min = *begin();
    LinkedList<ItemType>::iterator it_min = begin();

    for (LinkedList<ItemType>::iterator it = begin(); it != end(); it++)
    {
        if (*it < min)
        {
            min = *it;
            it_min = it;
        }
    }
    return it_min;
}

template<typename ItemType>
LinkedList<ItemType>::iterator LinkedList<ItemType>::findMin(LinkedList<ItemType>::iterator it_begin, LinkedList<ItemType>::iterator it_end)
{
    if (size_ > 0)
    { 
        ItemType min = *it_begin;
        LinkedList<ItemType>::iterator it_min = it_begin;

        for (LinkedList<ItemType>::iterator it = it_begin; it != it_end+1; it++)
        {
            if (*it < min)
            {
                min = *it;
                it_min = it;
            }
        }
        return it_min;
    }
    else return nullptr;
}

template<typename ItemType>
LinkedList<ItemType>::iterator LinkedList<ItemType>::findMax()
{
    ItemType max = *begin();
    LinkedList<ItemType>::iterator it_max = begin();

    for (LinkedList<ItemType>::iterator it = begin(); it != end(); it++)
    {
        if (*it > max)
        {
            max = *it;
            it_max = it;
        }
    }
    return it_max;
}

// isEmpty() - возвращает true, если список пуст;
template<typename ItemType>
bool LinkedList<ItemType>::isEmpty()
{
    if (head_ == nullptr && tail_ == nullptr)
        return true;
    else return false;
}

// очистка списка;
template<typename ItemType>
void LinkedList<ItemType>::clean()
{
    LinkedList<ItemType>::iterator it = begin();


        for (LinkedList<ItemType>::iterator next = (it + 1); next != end(); it = next, next++)
        {
            delete it.getNode();
            size_--;
        }
    delete it.getNode();
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

// сортировка списка;
template<typename ItemType>
void LinkedList<ItemType>::sort()
{
    for (int i = size_-1; i >= 0; i--)
    {
        LinkedList<ItemType>::iterator it = findMin(begin(), begin() + i);
        addToTail(*it);
        delete_Iterator(it);
    }
}

// присваивание(= );
template<typename ItemType>
LinkedList<ItemType>& LinkedList<ItemType>::operator =(LinkedList<ItemType>& const otherList)
{
    clean();
    *this += otherList;
    return *this;
}

// получение ссылки на ключ элемента([]);
template<typename ItemType>
ItemType& LinkedList<ItemType>::operator [] (uint32_t number)
{
    LinkedList<ItemType>::iterator it = begin() + number;
    return it.getNode()->getData();
}

// сравнение(== , != );
template<typename ItemType>
bool LinkedList<ItemType>::operator ==(LinkedList<ItemType>& const otherList)
{
    if (size_ == otherList.size_)
    {
        int i = 0;
        for (LinkedList<ItemType>::iterator it = begin(); it != end(); it++, i++)
        {
            if (it.getNode()->getData() != otherList[i])
                return false;
            return true;
        }
    }
    else return false;
}
template<typename ItemType>
bool LinkedList<ItemType>::operator !=(LinkedList<ItemType>& const otherList)
{
    return !(*this == otherList);
}


// сложение(конкатенация) списков(+, +=).
template<typename ItemType>
LinkedList<ItemType>& LinkedList<ItemType>:: operator += (LinkedList<ItemType>& const otherList)
{
    for (LinkedList<ItemType>::iterator it = otherList.begin(); it != otherList.end(); it++)
    {
        this->addToTail(it.getNode()->getData());
    }

    return *this;
}
template<typename ItemType>
LinkedList<ItemType> LinkedList<ItemType>:: operator + (LinkedList<ItemType>& const otherList)
{
    LinkedList<ItemType> NewList(*this);
    NewList += otherList;
    return NewList;
}



//**************************************************************************************************//
//                                               УЗЕЛ                                               //
//**************************************************************************************************//
template<typename ItemType>
LinkedList<ItemType>::ListNode* LinkedList<ItemType>::getHead() const {return head_;}

template<typename ItemType>
LinkedList<ItemType>::ListNode::ListNode(const ItemType& data, ListNode* const next, ListNode* const prev) : data_(data), next_(next), prev_(prev) {}

template<typename ItemType>
ItemType& LinkedList<ItemType>::ListNode::getData() {return data_;}

template<typename ItemType>
const ItemType& LinkedList<ItemType>::ListNode::getData() const { return data_;}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setData(const ItemType& data) {data_ = data;}

template<typename ItemType>
LinkedList<ItemType>::ListNode* LinkedList<ItemType>::ListNode::getLinkToNext() const {return next_;}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setLinkToNext(ListNode* const next){next_ = next;}

template<typename ItemType>
LinkedList<ItemType>::ListNode* LinkedList<ItemType>::ListNode::getLinkToPrev() const {return prev_;}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setLinkToPrev(ListNode* const prev) {prev_ = prev;}


//**************************************************************************************************//
//                                               ИТЕРАТОР                                           //
//**************************************************************************************************//
template<typename ItemType>
LinkedList<ItemType>::iterator LinkedList<ItemType>::begin() { return LinkedList<ItemType>::iterator(head_); }

template<typename ItemType>
LinkedList<ItemType>::iterator LinkedList<ItemType>::end() { return LinkedList<ItemType>::iterator(); }

template<typename ItemType>
LinkedList<ItemType>::const_iterator LinkedList<ItemType>::cbegin() const { return LinkedList<ItemType>::const_iterator(head_); }

template<typename ItemType>
LinkedList<ItemType>::const_iterator LinkedList<ItemType>::cend() const { return LinkedList<ItemType>::const_iterator();}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType>::TemplateIterator(LinkedList<ItemType>::ListNode* currentNode) : currentNode_(currentNode) {}

// получение ссылки через итератор
template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::ListNode* LinkedList<ItemType>::TemplateIterator<IteratorType>::getNode()
{
    return currentNode_;
}

template<typename ItemType>
template<typename IteratorType>
bool LinkedList<ItemType>::TemplateIterator<IteratorType>::operator!=(TemplateIterator<IteratorType> other)
{
    return currentNode_ != other.currentNode_;
}

template<typename ItemType>
template<typename IteratorType>
bool LinkedList<ItemType>::TemplateIterator<IteratorType>::operator==(TemplateIterator<IteratorType> other)
{
    return currentNode_ == other.currentNode_;
}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType>& LinkedList<ItemType>::TemplateIterator<IteratorType>::operator++()
{
    currentNode_ = currentNode_->getLinkToNext();
    return *this;
}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType> LinkedList<ItemType>::TemplateIterator<IteratorType>::operator++(int)
{
    TemplateIterator<IteratorType> copy(*this);
    currentNode_ = currentNode_->getLinkToNext();
    return copy;
}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType>& LinkedList<ItemType>::TemplateIterator<IteratorType>::operator--()
{
    currentNode_ = currentNode_->getLinkToPrev();
    return *this;
}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType> LinkedList<ItemType>::TemplateIterator<IteratorType>::operator--(int)
{
    TemplateIterator<IteratorType> copy(*this);
    currentNode_ = currentNode_->getLinkToPrev();
    return copy;
}
template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType> LinkedList<ItemType>::TemplateIterator<IteratorType>::operator+(int N)
{
    TemplateIterator<IteratorType> copy(*this);
    copy += N;
    return copy;
}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType>& LinkedList<ItemType>::TemplateIterator<IteratorType>::operator+=(int N)
{

    for (int i = 0; i < N; i++)
    {
        currentNode_ = currentNode_->getLinkToNext();
    }

    return *this;
}
template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType> LinkedList<ItemType>::TemplateIterator<IteratorType>::operator-(int N)
{
    TemplateIterator<IteratorType> copy(*this);
    copy -= N;
    return copy;
}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType>& LinkedList<ItemType>::TemplateIterator<IteratorType>::operator-=(int N)
{
    for (int i =  0; i< N; i++)
    {
        currentNode_ = currentNode_->getLinkToPrev();
    }
    return *this;
}

template<typename ItemType>
template<typename IteratorType>
IteratorType& LinkedList<ItemType>::TemplateIterator<IteratorType>::operator*()
{
    return currentNode_->getData();
}