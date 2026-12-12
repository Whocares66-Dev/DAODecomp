#pragma once

#include "ECBase/ECString.h"

class WStringArray
{
  public:
    ECBase::ECString *items;
    unsigned int count;
    WStringArray(unsigned int count = 0);
    ~WStringArray(); // 0x007CEFB0
    void Clear();
    void Resize(unsigned int count);
};
