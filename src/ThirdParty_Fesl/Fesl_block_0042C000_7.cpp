// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/TxnPacket.h"
#include <stdio.h>

extern const char *DAT_00BF19A0;

#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct FeslItem
{
    unsigned identifier;
    int unk4, unk8, unkC;
    int unk10[4];
    int unk20, unk24;
    int unk28[4];
    int unk38, unk3C, unk40, unk44, unk48, unk4C;
    int unk50, unk54, unk58;

    __forceinline void Clear()
    {
        unk4 = 0;
        identifier = 0;
        unk38 = 0;
        unk3C = 0;
        unk50 = 0;
        unk54 = 0;
        unk4C = 0;
        unk20 = 0;
        unk24 = 0;
        memset(unk28, 0, sizeof(unk28));
        unk8 = 0;
        unkC = 0;
        memset(unk10, 0, sizeof(unk10));
        unk58 = 0;
    }
};

struct Vec
{
    FeslItem *first;
    FeslItem *last;
    FeslItem *end;
};

struct Manager
{
    int pad0[3];
    unsigned lastIdentifier;
    int pad10[7];
    Vec items;

    FeslItem *FUN_0042FC80();
};

struct TitleParametersImpl
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual int GetDefaultMaxSimultaneousTransactionCount();
};

struct Provider
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual TitleParametersImpl *vf14();
};

struct Logger
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void __cdecl Log(int, const char *, ...);
};

void __fastcall FUN_0042F740(FeslItem **);

// From src/ThirdParty_Fesl/0x0042FC80_FUN_0042FC80.cpp
// Reuses or appends an outbound transaction slot and assigns it a new
// identifier.
// FUNCTION: 0x0042FC80
FeslItem *Manager::FUN_0042FC80()
{
    FeslItem *result = 0;
    Vec *v = &items;
    unsigned n = v->last - v->first;
    for (unsigned i = 0; i < n; ++i)
    {
        FeslItem *p = &items.first[i];
        if (!p->identifier)
        {
            p->Clear();
            result = p;
            break;
        }
    }
    if (!result)
    {
        FUN_0042F740(&v->first);
        result = items.last - 1;
        TitleParametersImpl *params = reinterpret_cast<Provider *>(DAT_00C1DA08)->vf14();
        Logger *log = reinterpret_cast<Logger *>(DAT_00C1D9E8);
        unsigned count = v->last - v->first;
        log->Log(0x100,
                 "Warning: You currently have %d simultaneous outbound transactions, "
                 "but TitleParameters::GetDefaultMaxSimultaneousTransactionCount() is "
                 "only %d.  "
                 "You should bump up the count in TitleParameters.\n\n",
                 count, params->GetDefaultMaxSimultaneousTransactionCount());
    }
    unsigned identifier = ++lastIdentifier;
    result->unk4 = 0;
    result->identifier = identifier;
    return result;
}

const char *DAT_00BF19A0;
