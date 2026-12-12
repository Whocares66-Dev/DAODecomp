#pragma once

#include "ECBase/ECString.h"

extern ECBase::ECString g_emptyWString;

class WStringArray
{
  public:
    ECBase::ECString *items;
    unsigned int count;
    WStringArray(unsigned int count = 0);
    ~WStringArray(); // 0x007CEFB0
    ECBase::ECString &operator[](unsigned int i)
    {
        if (i >= count)
            return g_emptyWString;
        return items[i];
    }
    void Clear();
    void Resize(unsigned int count);
};
