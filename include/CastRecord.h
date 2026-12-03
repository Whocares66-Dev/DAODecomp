#pragma once
#include "Math/Vector4f.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
class CastRecord
{
  public:
    void Reset();
    CastRecord();
    CastRecord &operator=(const CastRecord &other);
    int ability;
    unsigned int targetId;
    int result;
    int impactCounter;
    Math::Vector4f location;
    ECBase::ECString eventName;
    unsigned int itemId;
    int targetHook;
};
