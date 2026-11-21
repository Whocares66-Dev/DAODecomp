#include <intrin.h>
#include <new>
#pragma intrinsic(_WriteBarrier)

class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8;
    int* unkC;
};

class GFxTextureGlyph : public GRefCountBaseImpl {
public:
    GFxTextureGlyph() throw() : unk10(0), unk14(0) {}
    virtual ~GFxTextureGlyph();
    unsigned unk10, unk14;
    int pad18[6];
};

class GMemory {
public:
    static void __stdcall Free(void*);
};

struct ArrayData {
    GFxTextureGlyph* data;
    unsigned size, capacity;
    void FUN_00922B30(unsigned);
    void FUN_00911600(unsigned);
    __forceinline void ResizeNoConstruct(unsigned, unsigned);
};

__forceinline void ArrayData::ResizeNoConstruct(unsigned n, unsigned old)
{
    size = n;
    if (n < old) {
        for (unsigned i = n; i < old; ++i)
            data[i].~GFxTextureGlyph();
    }
    unsigned packed = capacity;
    unsigned cap = packed & 0x3fffffff;
    if (!n) {
        unsigned mode = packed >> 30;
        if (!mode || !(((unsigned char)(mode >> 1) & 1) && 0 < cap || (mode & 1))) {
            (volatile unsigned&)capacity = packed & 0xc0000000;
            GFxTextureGlyph* p = (GFxTextureGlyph* volatile&)data;
            if (p)
                GMemory::Free(p);
            data = 0;
        }
    } else if (size > (packed & 0x3fffffff) || size <= (cap >> 1)) {
        FUN_00922B30(size + (size >> 2));
    }
}

// Resizes the texture glyph array, destroying removed glyphs and constructing new ones.
// FUNCTION: 0x00911600
void ArrayData::FUN_00911600(unsigned n)
{
    unsigned old = size;
    ResizeNoConstruct(n, old);
    _WriteBarrier();
    if (old < n) {
        for (unsigned i = old; i < n; ++i)
            new (&data[i]) GFxTextureGlyph;
    }
}
