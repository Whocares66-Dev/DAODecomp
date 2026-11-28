#pragma once

#include "ECBase/ECString.h"

class WStringArray
{
  public:
    ECBase::ECString *items;
    unsigned int count;
    WStringArray(unsigned int count = 0);
    ~WStringArray()
    {
        Clear();
    }
    void Clear();
    void Resize(unsigned int count);
};
