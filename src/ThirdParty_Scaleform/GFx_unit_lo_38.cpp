#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"

struct RefObj
{
    int pad[3];
    int refs;
    void FUN_009802B0();
};
struct RefCountedStringManager
{
    int *FUN_0091FA10(int *, const char *);
};
struct Value
{
    unsigned char type;
    int pad[3];
    bool FUN_00982F20(RefCountedStringManager *);
    void FUN_00983360();
};
struct GFxSprite
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual bool f3();
    bool FUN_00967F80();
    char pad4[0x6c];
    unsigned char *unk70;
    char pad74[0xc];
    int unk80;
    char pad84[8];
    volatile short unk8C;
    char pad8e[0x36];
    RefCountedStringManager unkC4;
    char padC5[0x77];
    int unk13C;
    bool FUN_00967FC0();
};
// Determines whether the sprite is tab enabled.
// From src/ThirdParty_Scaleform/0x00967FC0_FUN_00967FC0.cpp
// FUNCTION: 0x00967FC0
bool GFxSprite::FUN_00967FC0()
{
    if (!f3())
        return false;
    union {
        unsigned short flags;
        unsigned value;
    } f;
    f.flags = unk8C;
    f.flags &= 0x60;
    if (!f.flags)
    {
        unsigned char *holder = unk70;
        if (holder)
        {
            Value v;
            v.type = 0;
            int str;
            bool result =
                ((GASObjectInterface *)(holder + 0x10))
                    ->GetMemberRaw(reinterpret_cast<GASStringContext *>(&unk13C),
                                   *reinterpret_cast<const GASString *>(unkC4.FUN_0091FA10(&str, "tabEnabled")),
                                   (GASValue *)&v);
            RefObj *ref = (RefObj *)str;
            if (--ref->refs == 0)
                ref->FUN_009802B0();
            if (result)
            {
                bool b = v.FUN_00982F20(&unkC4);
                if (v.type >= 5)
                    v.FUN_00983360();
                return b;
            }
            if (v.type >= 5)
                v.FUN_00983360();
        }
        return FUN_00967F80() || unk80 > 0;
    }
    return f.flags == 0x60;
}
