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

    ECBase::ECString name;        // +0x0
    Math::VectorUA4f colours[10]; // +0x1C
    __forceinline Math::VectorUA4f &Colour(int i)
    {
        return colours[i];
    }
    const Math::VectorUA4f &Colour(int i) const
    {
        return colours[i];
    }
};
