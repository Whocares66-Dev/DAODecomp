#pragma once

#include "ECBase/ECString.h"
#include "Math/Vector3.h"

namespace Physics
{
class MaterialPrototype
{
  public:
    int IsAnisotropic();
    MaterialPrototype();
    __forceinline int InitInts()
    {
        materialFlags = 0;
        frictionCombineMode = 0;
        return 0;
    }
    float dynamicFriction, staticFriction, restitution, dynamicFrictionV, staticFrictionV;
    char pad_0014[0xC];
    Vector3 anisotropyDirection;
    int unk2C;
    volatile int materialFlags, frictionCombineMode, restitutionCombineMode;
    ECBase::ECString name;
    char pad58[8];
};
} // namespace Physics
