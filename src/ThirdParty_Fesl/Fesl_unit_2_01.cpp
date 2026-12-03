// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
struct FeslData
{
    int text[16];
    int unk40, unk44;
    char unk48;
    void FUN_00431710(int, int);
};
struct FeslSink
{
    virtual void unk0();
    virtual void Send(int, void *);
};
struct PacketSender
{
    int unk0;
    FeslSink *sink;
    int unk8, unkC, unk10, unk14;
};
struct Packet
{
    int type, subtype;
    FeslData data;
    int padding[16];
};
// Sends a type 6 packet containing a copy of the supplied data when inactive.
// From src/ThirdParty_Fesl/0x004334E0_FUN_004334E0.cpp
// FUNCTION: 0x004334E0
void __fastcall FUN_004334E0(PacketSender *self, void *, FeslData *input)
{
    if (!self->unk14)
    {
        Packet p;
        p.type = 6;
        p.subtype = 1;
        p.data.unk40 = 0;
        p.data.unk44 = 0;
        p.data.unk48 = 0;
        *(char *)p.data.text = 0;
        if (!input)
            *(char *)p.data.text = 0;
        else
            strncpy((char *)p.data.text, (const char *)input->text, 64);
        p.data.unk48 = input->unk48;
        p.data.FUN_00431710(input->unk40, input->unk44);
        self->sink->Send(12, &p);
        p.data.FUN_00431710(0, 0);
    }
}

#include "Fesl/AllocatorImpl.h"
class FeslObject
{
  public:
    void FUN_00431710(int, int);
};
struct FeslState
{
    void FUN_00433890();
};
struct FeslContext
{
    int unk0;
    FeslState state;
};
struct FeslInner
{
    char pad[8];
    FeslContext *context;
};
struct FeslOuter
{
    char pad[0x7c];
    FeslInner *inner;
};
class FeslOwner
{
  public:
    char pad[4];
    FeslOuter *outer;
    char pad8[8];
    FeslObject *object;
    void FUN_00433D40(int);
};
// Releases the owned object and notifies the associated context.
// From src/ThirdParty_Fesl/0x00433D40_FUN_00433D40.cpp
// FUNCTION: 0x00433D40
void FeslOwner::FUN_00433D40(int unused)
{
    if (object)
    {
        object->FUN_00431710(0, 0);
        Fesl::AllocatorImpl *allocator = Fesl::Allocator::GetInstance();
        allocator->vf08_Free(object, 0);
        object = 0;
    }
    outer->inner->context->state.FUN_00433890();
}

struct FeslInnerWithInlineState
{
    int unk0;
    FeslState state;
};
struct FeslOuterWithInlineState
{
    int unk0;
    FeslInnerWithInlineState *unk4;
};
struct FeslContextWithInlineState
{
    char pad0[0x7c];
    FeslOuterWithInlineState *unk7C;
};
struct FeslUnk
{
    int unk0;
    FeslContextWithInlineState *unk4;
    int unk8;
    int unkC;
    FeslObject *unk10;
    void FUN_00433D90(int);
};
// Releases the object at +0x10 and updates the associated state.
// From src/ThirdParty_Fesl/0x00433D90_FUN_00433D90.cpp
// FUNCTION: 0x00433D90
void FeslUnk::FUN_00433D90(int)
{
    if (unk10)
    {
        unk10->FUN_00431710(0, 0);
        Fesl::Allocator::GetInstance()->vf08_Free(unk10, 0);
        unk10 = 0;
    }
    unk4->unk7C->unk4->state.FUN_00433890();
}
