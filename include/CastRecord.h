#pragma once
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
class CastRecord
{
  public:
    void Reset();
    CastRecord();
    int ability;
    unsigned int targetId;
    int result;
    int impactCounter;
    Vector3f location; // assigned with a bare movaps (operator= 0x0069EBF0)
    ECBase::ECString eventName;
    unsigned int itemId;
    int targetHook;
};
