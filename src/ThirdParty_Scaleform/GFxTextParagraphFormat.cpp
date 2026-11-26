#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

// Scaleform: GFxTextParagraphFormat constructor. Calls the GRefCountBaseImpl constructor, zeroes the
// paragraph-format fields at +0x10..+0x2A, then stores its vftable.



class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
    GFxTextParagraphFormat();
    virtual ~GFxTextParagraphFormat();
    int unk10;
    short unk14;
    short unk16;
    short unk18;
    short unk1A;
    short unk1C;
    int unk20;
    int unk24;
    unsigned char unk28;
    short unk2A;
};

struct Obj {
    int pad0[4];
    int* link;
    unsigned short a, b, c, d, e;
    unsigned int f;
    unsigned int g;
    unsigned char h;
    unsigned short i;
    void Finish(int* other);
    Obj* CopyFrom(const Obj& other);
};

// From src/ThirdParty_Scaleform/0x00920570_FUN_00920570.cpp
// FUNCTION: 0x00920570
GFxTextParagraphFormat::GFxTextParagraphFormat()
{
    unk10 = 0;
    unk14 = 0;
    unk16 = 0;
    unk18 = 0;
    unk1A = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2A = 0;
}

// From src/ThirdParty_Scaleform/0x009A0710_FUN_009A0710.cpp
// FUNCTION: 0x009A0710
Obj* Obj::CopyFrom(const Obj& other) {
    a = other.a; b = other.b; c = other.c; d = other.d; e = other.e;
    f = other.f; h = other.h; g = other.g; i = other.i;
    Finish(other.link);
    return this;
}
