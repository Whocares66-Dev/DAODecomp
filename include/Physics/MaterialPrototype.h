#pragma once

// Callers that isolate only the STL supply their own containers later.
// Make any previously included standard declarations visible to the isolated STL.
#ifdef std
#pragma push_macro("std")
#undef std
namespace std {}
namespace MaterialPrototypeStd = ::std;
#pragma pop_macro("std")
#ifndef ECBase
namespace std { using namespace MaterialPrototypeStd; }
#endif
#endif
#pragma push_macro("std")
#if defined(ECBase)
#undef std
#endif
#pragma push_macro("NOMINMAX")
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "ECBase/ECString.h"
#pragma pop_macro("NOMINMAX")
#pragma pop_macro("std")
#if defined(std) && defined(ECBase)
namespace std { using MaterialPrototypeStd::wstring; }
#endif

namespace Physics {
class MaterialPrototype {
public:
    int IsAnisotropic();
    MaterialPrototype();
    __forceinline int InitInts() { unk30 = 0; unk34 = 0; return 0; }
    float unk0, unk4, unk8, unkC, unk10;
    char pad_0014[0xC];
    float unk20, unk24, unk28;
    int unk2C;
    volatile int unk30, unk34, unk38;
    ECBase::ECString name;
    char pad58[8];
};
}

