// Candidate for 0x009442C0 FUN_009442C0. Check: python tools/daocheck.py <this file>

#include "GFxResource.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)

class GMatrix2D
{
public:
    float M[2][3];
    void SetIdentity() throw();
};

class __declspec(novtable) GFxStaticTextCharacterDef : public GFxResource
{
public:
    static int vftable;
    GFxStaticTextCharacterDef();
    int unkC;
    int pad10[4];
    GMatrix2D mat20;
    int unk38;
    int unk3C;
    int unk40;
    unsigned char unk44;
};

// FUNCTION: 0x009442C0
GFxStaticTextCharacterDef::GFxStaticTextCharacterDef() : GFxResource(*this)
{
    _ReadBarrier();
    unk4 = 1;
    unk8 = 0;
    unkC = 0x40000;
    *(volatile int *)this = (int)&GFxStaticTextCharacterDef::vftable;
    mat20.SetIdentity();
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
}
