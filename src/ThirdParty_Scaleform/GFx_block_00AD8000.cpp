#include <windows.h>

struct ScaleformState
{
    unsigned char unk0;
    void FUN_00983360();
};
extern ScaleformState DAT_00C3FB84;

// Forwards to the Scaleform state handler when the state byte is above four.

namespace GMemory
{
void __stdcall Free(void *ptr);
}
extern long *DAT_00C3FB98;
// Releases the reference held by the global pointer.

class GFxVertexInterface
{
  public:
    virtual ~GFxVertexInterface()
    {
    }
};

extern GFxVertexInterface DAT_00C3FC44;

// From src/ThirdParty_Scaleform/0x00AD90E0_FUN_00AD90E0.cpp
// FUNCTION: 0x00AD90E0
void FUN_00AD90E0()
{
    if (DAT_00C3FB84.unk0 >= 5)
        DAT_00C3FB84.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x00AD9120_FUN_00AD9120.cpp
// FUNCTION: 0x00AD9120
void FUN_00AD9120()
{
    long *ptr = DAT_00C3FB98;
    long count = InterlockedExchangeAdd(DAT_00C3FB98 + 2, -1) - 1;
    if (!count)
        GMemory::Free(ptr);
}

// From src/ThirdParty_Scaleform/0x00AD9230_FUN_00AD9230.cpp
// FUNCTION: 0x00AD9230
void FUN_00AD9230()
{
    DAT_00C3FC44.~GFxVertexInterface();
}
