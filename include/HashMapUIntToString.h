#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"

class HashMapUIntToString : public ECBase::ECHashMap<unsigned int, ECBase::ECString>
{
  public:
    unsigned char TryInsert(unsigned int *key, const ECBase::ECString &text); // 0x00412E20
};
