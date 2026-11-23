#pragma once
#include "Core/PointerArray.h"

template<class T>
class FixedArray : public Core::PointerArray {
public:
    FixedArray(unsigned int count = 0);
    ~FixedArray() throw();
};

