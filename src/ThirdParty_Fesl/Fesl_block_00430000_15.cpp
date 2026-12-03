// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
struct FeslTarget
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void Slot20();
};
struct FeslInner
{
    char pad[0x24];
    FeslTarget *target;
};
struct FeslOuter
{
    int unk0;
    FeslInner *inner;
    void Forward();
};

#include <string.h>

// From src/ThirdParty_Fesl/0x00432660_FUN_00432660.cpp
// Forwards to virtual slot 20 of the target held by the inner object, if there
// is one.
// FUNCTION: 0x00432660
void FeslOuter::Forward()
{
    FeslInner *p = inner;
    if (p != 0)
        p->target->Slot20();
}

