#include "GASEnvironment.h" // verified class header (tools/adopt.py)
#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"

class RefThing
{
  public:
    int *FUN_00419080();
};
class GFxMouseState
{
  public:
    int *unk0;
    RefThing *unk4;
    int *unk8;
    RefThing *unkC;
    char pad10[0x1c];
    unsigned char unk2C_0 : 1;
    unsigned char unk2C_1 : 1;
    unsigned char unk2C_rest : 6;
    void SetActiveEntity(RefThing *);
};
__forceinline void release(int *p)
{
    if (p && --*p == 0)
        GMemory::Free(p);
}
__forceinline void setflag(GFxMouseState *s, RefThing *p)
{
    s->unk2C_0 = p == 0;
}
// From src/ThirdParty_Scaleform/0x00952150_GFxMouseState_SetActiveEntity.cpp
// FUNCTION: 0x00952150
void GFxMouseState::SetActiveEntity(RefThing *entity)
{
    if (unk0)
        ++*unk0;
    release(unk8);
    RefThing *target = entity;
    unk8 = (int *volatile &)unk0;
    target = (RefThing *volatile &)entity;
    _ReadWriteBarrier();
    unkC = unk4;
    _ReadWriteBarrier();
    unk2C_1 = unk2C_0;
    unk4 = target;
    if (target)
    {
        int *p = target->FUN_00419080();
        release(unk0);
        unk0 = p;
    }
    else
    {
        release(unk0);
        unk0 = 0;
    }
    setflag(this, target);
}
