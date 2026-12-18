#pragma once 
#include <iostream>
using namespace std;

template<typename T>
T smallest(const T& first, const T& second) {
    if(first < second)
        return first;
    return second;
}