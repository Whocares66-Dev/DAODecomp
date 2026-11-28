#include "gfx/GRefCount.h"
#include "GFxTextureGlyph.h"
#include <new>
extern "C" void _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)

__forceinline void ArrayData::ResizeNoConstruct(unsigned n, unsigned old)
{
    size = n;
    if (n < old)
    {
        for (unsigned i = n; i < old; ++i)
            data[i].~GFxTextureGlyph();
    }
    unsigned packed = capacity;
    unsigned cap = packed & 0x3fffffff;
    if (!n)
    {
        unsigned mode = packed >> 30;
        if (!mode || !(((unsigned char)(mode >> 1) & 1) && 0 < cap || (mode & 1)))
        {
            (volatile unsigned &)capacity = packed & 0xc0000000;
            GFxTextureGlyph *p = (GFxTextureGlyph *volatile &)data;
            if (p)
                GMemory::Free(p);
            data = 0;
        }
    }
    else if (size > (packed & 0x3fffffff) || size <= (cap >> 1))
    {
        FUN_00922B30(size + (size >> 2));
    }
}

// From src/ThirdParty_Scaleform/0x00911600_FUN_00911600.cpp
// FUNCTION: 0x00911600
void GFxTextureGlyph::FUN_00911600(unsigned n)
{
    // Callers pass the glyph array descriptor as the receiver.
    ArrayData *array = reinterpret_cast<ArrayData *>(this);
    unsigned old = array->size;
    array->ResizeNoConstruct(n, old);
    _WriteBarrier();
    if (old < n)
    {
        for (unsigned i = old; i < n; ++i)
            ::new (&array->data[i]) GFxTextureGlyph;
    }
}

// From src/ThirdParty_Scaleform/0x00960000_FUN_00960000.cpp
// FUNCTION: 0x00960000
GFxTextureGlyph *GFxTextureGlyph::FUN_00960000(unsigned index)
{
    if (index >= unk24)
    {
        static GFxTextureGlyph fallback;
        return &fallback;
    }
    return unk20 + index;
}

// From src/ThirdParty_Scaleform/0x00AD9090_FUN_00AD9090.cpp
// FUNCTION: 0x00AD9090
void GFxTextureGlyph::FUN_00AD9090()
{
    *reinterpret_cast<void **>(&DAT_00C3FB04) = &GFxTextureGlyph::vftable;
    if (DAT_00C3FB14 == 0 && DAT_00C3FB18 != 0)
        DAT_00C3FB18->Release();
    DAT_00C3FB04.~GRefCountBaseImpl();
}
