#include "Physics/IPhysicsTriggerReport.h"
#include "Physics/ISimulatable.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

void operator delete(void *) throw();
extern bool __fastcall FUN_0041D4A0(int year);

void __cdecl operator delete(void *) throw();

namespace Physics
{
}

struct FeslObject
{
    virtual ~FeslObject();
};
struct FUN_0041E300
{
    char pad0[4];
    FeslObject *unk04;
    char pad08[0xd4];
    FeslObject *unkDC;
    FeslObject *unkE0;
    void Remove(int value);
    void FUN_0041E330();
};

struct FeslRes
{
    virtual void v0();
    virtual void v1();
    virtual void Release(int flag);
};
struct FeslMgr
{
    char pad0[0x6c];
    FeslRes *unk6C;
    char pad70[0xc];
    FeslRes *unk7C;
    char pad80[4];
    FeslRes *unk84;
    char pad88[0x44];
    FeslObject *unkCC;
    void FUN_0041E330();
};
extern FeslMgr *DAT_00C1D9E4;

static __forceinline void FreeRes(FeslRes *&p)
{
    if (p)
        p->Release(1);
    p = 0;
}

// From src/ThirdParty_Fesl/0x0041D480_FUN_0041D480.cpp
// FUNCTION: 0x0041D480
int __fastcall FUN_0041D460(void *self)
{
    if (*(int *)((char *)self + 0x8) == 0 && *(int *)((char *)self + 0x10) == 0)
        return 0;
    return 1;
}

// From src/ThirdParty_Fesl/0x0041E330_FUN_0041E330.cpp
// Removes the registered object and releases three owned objects.
// FUNCTION: 0x0041E330
void FUN_0041E300::FUN_0041E330()
{
    if (unkDC)
    {
        Remove(unkE0 ? (int)unkE0 + 8 : 0);
        delete unkE0;
        unkE0 = 0;
        delete unkDC;
        unkDC = 0;
        delete unk04;
        unk04 = 0;
    }
}

// From src/ThirdParty_Fesl/0x0041F700_FUN_0041F700.cpp
// Tears down the global Fesl manager's owned objects.
// FUNCTION: 0x0041F700
void FUN_0041F700()
{
    DAT_00C1D9E4->FUN_0041E330();
    FeslObject *&a = DAT_00C1D9E4->unkCC;
    if (a)
        delete a;
    a = 0;
    FreeRes(DAT_00C1D9E4->unk6C);
    FreeRes(DAT_00C1D9E4->unk7C);
    FreeRes(DAT_00C1D9E4->unk84);
}
