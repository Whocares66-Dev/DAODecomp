#pragma once
#include "GRefCountBaseImpl.h"

template<class T> class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

#include "GFxResource.h"



class GFxTextureGlyph : public GRefCountBase<GFxTextureGlyph> {
public:
    GFxTextureGlyph() throw() : unk10(0), unk14(0) {}
    virtual ~GFxTextureGlyph();
    GFxTextureGlyph* FUN_00960000(unsigned index);
    void FUN_00911600(unsigned n);
    static void FUN_00AD9090();
    static int vftable;
    unsigned unk10;
    GFxResource* unk14;
    int pad18[2];
    GFxTextureGlyph* unk20;
    unsigned unk24;
    int unk28[2];
};

class GMemory {
public:
    static void __stdcall Free(void*);
};

struct ArrayData {
    GFxTextureGlyph* data;
    unsigned size, capacity;
    void FUN_00922B30(unsigned);

    __forceinline void ResizeNoConstruct(unsigned, unsigned);
};

extern int DAT_00C3FB14;

extern GFxResource* DAT_00C3FB18;

extern GRefCountBaseImpl DAT_00C3FB04;


// The 0x30-byte array stride is visible in 0x00911600 and 0x00960000.
typedef char GFxTextureGlyph_size_must_be_0x30[sizeof(GFxTextureGlyph) == 0x30 ? 1 : -1];
