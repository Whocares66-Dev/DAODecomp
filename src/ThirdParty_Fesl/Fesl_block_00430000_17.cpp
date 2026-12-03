// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AllocatorImpl.h"
struct FeslInner
{
    char pad[0x92c];
    void *unk92C;
    void *AllocTermsOfService(int size);
};

struct FeslEvent
{
    int type;
    int createFlags;
    char send;
    char flag9;
};
struct FeslListener
{
    virtual void unk0();
    virtual void Notify(int, FeslEvent *);
};
struct FeslObject
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    FeslListener *unk4;
    int pad8[3];
    FeslEvent unk14;
    char pad20[0x49c];
    int unk4BC;
    void FUN_00432A90(bool);
};

// From src/ThirdParty_Fesl/0x004326A0_FUN_004326A0.cpp
// Frees the existing buffer and allocates a replacement for a positive size.
// FUNCTION: 0x004326A0
void *FeslInner::AllocTermsOfService(int size)
{
    if (unk92C)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(unk92C, 0);
        unk92C = 0;
    }
    if (size > 0)
        unk92C = Fesl::Allocator::GetInstance()->vf07_Allocate(size, 0);
    return unk92C;
}

// From src/ThirdParty_Fesl/0x00432A90_FUN_00432A90.cpp
// Dispatches an event or invokes the virtual handler based on the argument and
// state.
// FUNCTION: 0x00432A90
void FeslObject::FUN_00432A90(bool value)
{
    if (value)
    {
        if (unk4BC == 1)
        {
            FeslEvent event;
            event.createFlags = 0;
            event.send = 0;
            event.flag9 = 0;
            event.type = 5;
            unk4->Notify(11, &event);
        }
        else
        {
            unk4->Notify(7, &unk14);
        }
    }
    else
    {
        v50();
    }
}
