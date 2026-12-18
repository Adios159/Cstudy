#include "stack.h"

template<typename T>
Stack<T>::Stack(int cap) {
    this->capacity = cap;
    this->size = 0;
    ptr = new T[capacity];
}

template<typename T>
Stack<T>::~Stack() {
    delete[] ptr;
}

template<typename T>
void Stack<T>::push(const T& element) {
    if(size < capacity) {
        ptr[size] = element;
        size++;
    }
    else {
        cout << "STACK OVERFLOW\n";
        assert(false);
    }
}

template<typename T>
T Stack<T>::pop() {
    if(size > 0) {
        T temp = ptr[size - 1];
        size--;
        return temp;
    }
    else {
        cout << "STACK UNDERFLOW\n";
        assert(false);
    }
}