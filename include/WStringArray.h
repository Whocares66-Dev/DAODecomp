#pragma once
#include "ECBase/ECString.h"
#include "FixedArray.h"

template <> class FixedArray<ECBase::ECString>
{
  public:
    ECBase::ECString *items;
    unsigned int count;
    FixedArray(unsigned int count = 0);
    ~FixedArray();
    ECBase::ECString &operator[](unsigned int i)
    {
        if (i >= count)
            return s_default;
        return items[i];
    }
    void Clear();
    void Resize(unsigned int count);
    static ECBase::ECString s_default;
};
typedef FixedArray<ECBase::ECString> WStringArray;
