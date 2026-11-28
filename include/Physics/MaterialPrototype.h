#pragma once

#include "ECBase/ECString.h"

namespace Physics
{
class MaterialPrototype
{
  public:
    int IsAnisotropic();
    MaterialPrototype();
    __forceinline int InitInts()
    {
        unk30 = 0;
        unk34 = 0;
        return 0;
    }
    float unk0, unk4, unk8, unkC, unk10;
    char pad_0014[0xC];
    float unk20, unk24, unk28;
    int unk2C;
    volatile int unk30, unk34, unk38;
    ECBase::ECString name;
    char pad58[8];
};
} // namespace Physics
