// Candidate for 0x009442C0 FUN_009442C0. Check: python tools/daocheck.py <this file>

class GMatrix2D
{
public:
    float M[2][3];
    void SetIdentity();
};

class GFxResource
{
public:
    static int vftable;
    int vptr;
    GFxResource()
    {
        *(volatile int *)this = (int)&GFxResource::vftable;
        *(volatile int *)&unk4 = 1;
        unk8 = 0;
        unkC = 0x40000;
    }
    int unk4;
    int unk8;
    int unkC;
    int pad10[4];
};

class GFxStaticTextCharacterDef : public GFxResource
{
public:
    static int vftable;
    GFxStaticTextCharacterDef();
    GMatrix2D mat20;
    int unk38;
    int unk3C;
    int unk40;
    unsigned char unk44;
};

// FUNCTION: 0x009442C0
GFxStaticTextCharacterDef::GFxStaticTextCharacterDef()
{
    *(volatile int *)this = (int)&GFxStaticTextCharacterDef::vftable;
    mat20.SetIdentity();
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 0;
}
