#pragma once
#include "sp.h"

class Integer {
    private:
        SP sp;
    public:
        Integer(int val);
        ~Integer();
        int getValue();
};