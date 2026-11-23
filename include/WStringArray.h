#pragma once

#include "VC8StringOperations.h"

class WStringArray {
public:
    std::wstring* items;
    int count;
    WStringArray(unsigned int count);
    void Clear();
    void Resize(unsigned int count);
};
