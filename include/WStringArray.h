#pragma once

#include "VC8StringOperations.h"

class WStringArray {
public:
    std::wstring* items;
    unsigned int count;
    WStringArray(unsigned int count = 0);
    ~WStringArray() { Clear(); }
    void Clear();
    void Resize(unsigned int count);
};
