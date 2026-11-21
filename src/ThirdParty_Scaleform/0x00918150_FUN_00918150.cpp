// Candidate for 0x00918150 FUN_00918150. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)


// Copies a four-word record; the last word is a ref-counted pointer that is addref'd
// when the word before it (+8) is zero.
class GFxRecord4 {
public:
    int unk0;
    int unk4;
    int unk8;
    GRefCountBaseImpl* unkC;

    GFxRecord4& operator=(const GFxRecord4& other);
};

// FUNCTION: 0x00918150
GFxRecord4& GFxRecord4::operator=(const GFxRecord4& other)
{
    unk0 = other.unk0;
    unk4 = other.unk4;
    unk8 = other.unk8;
    unkC = other.unkC;
    if (unk8 == 0 && unkC != 0) {
        unkC->AddRef();
    }
    return *this;
}
