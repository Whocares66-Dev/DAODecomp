#pragma once
// TintBlock: a named set of ten tint colours (0xBC bytes). CAppearance holds
// one at +0x6C; a std::vector<TintBlock> divides by 0xBC (0x0069FB10).
// Constructor 0x00748280 fills colours 0 and 1 from Zero(), 2..9 with
// (1,1,1,1).
#include "Math/VectorUA4f.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class TintBlock
{
  public:
    TintBlock();                                   // 0x00748280
    TintBlock(const TintBlock &src);               // 0x0069EC70
    TintBlock &operator=(const TintBlock &source); // 0x0069F6A0
    static void __thiscall CopyColors(void *context, TintBlock *dest,
                                      TintBlock *source); // 0x007481A0
    static void __thiscall CopySkinColor(void *context, TintBlock *dest,
                                         TintBlock *source); // 0x007488F0
    static void __thiscall CopyOtherColors(void *context, TintBlock *dest,
                                           TintBlock *source); // 0x00748930

    ECBase::ECString name; // +0x0
    // Ten Math::VectorUA4f, kept as raw storage: the constructor builds them with
    // explicit constructor calls, and a member array would add a loop over
    // VectorUA4f's out-of-line default constructor that the exe does not have.
    float colourStorage[40]; // +0x1C
    __forceinline Math::VectorUA4f &Colour(int i)
    {
        return ((Math::VectorUA4f *)colourStorage)[i];
    }
    __forceinline const Math::VectorUA4f &Colour(int i) const
    {
        return ((const Math::VectorUA4f *)colourStorage)[i];
    }
};

typedef char TintBlock_colourStorage_at_0x1C[offsetof(TintBlock, colourStorage) == 0x1C ? 1 : -1];
typedef char TintBlock_size_is_0xBC[sizeof(TintBlock) == 0xBC ? 1 : -1];
