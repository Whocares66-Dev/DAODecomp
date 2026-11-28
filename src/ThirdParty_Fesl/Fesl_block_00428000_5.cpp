// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <intrin.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <new>
#include <string.h>
#include "Fesl/Allocator.h"

typedef struct
{
    int unk0[6];
    void *unk18;
    int unk1C[12];
    void(__cdecl *unk4C)(void *);
} Entry;
typedef struct
{
    int unk0[65];
    Entry *unk104;
    Entry *unk108;
} State;
// Calls each entry's callback and clears the active range.

struct FeslBuf
{
    char pad0[0x18];
    int unk18;
    char pad1c[0xc];
    int unk28;
    void Reset();
};
struct FeslObject : FeslBuf
{
    void FUN_00424580(unsigned, unsigned);
    void FUN_00424690(const char *, const char *);
};
typedef void(__thiscall *WriteAttrs)(void *, FeslObject *, const char *, const char *);
// Builds a lobby list request and writes its filters and favorites.

struct FeslPacket
{
    int pad0[6];
    unsigned int unk18;
    int pad1[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const wchar_t *name, int value);
};
extern const wchar_t DAT_00AE32BC[];

struct FeslMessage
{
    int pad[6];
    int unk18;
    int pad1[3];
    int unk28;
    void FUN_0041FE20();
    void FUN_00424580(const char *, int);
    void FUN_00424690(const char *, const char *);
};
// Initializes a message and sets its identifiers and reason.

extern Fesl::Allocator *DAT_00C1D9E0;

struct FeslBaseA
{
    virtual void a0() = 0;
};
struct FeslBaseB
{
    int unk8;
    FeslBaseB(int p) : unk8(p)
    {
    }
    virtual void b0() = 0;
};
struct FeslObj : FeslBaseA, FeslBaseB
{
    FeslObj(int p) : FeslBaseB(p)
    {
        FUN_004238B0();
    }
    virtual void a0();
    virtual void b0();
    void FUN_004238B0() throw();
};

// Creates a 12-byte object through the FESL allocator.

// Initializes two fields of the shared Fesl object.

struct FeslFields
{
    int a0, a1, a2, a3, a4, a5, a6, a7;
    int unk20;
    int b0, b1, b2, b3, b4, b5, b6;
    void *FUN_00424460(unsigned char *, int);
};
struct Param
{
    void FUN_00422640(FeslFields *);
    int unk00;
    int unk04;
    char pad08[0x18];
    int unk20;
    int unk24;
    int unk28;
    char pad2c[0xc];
    struct Result *unk38;
};
struct Result
{
    char pad[0x20];
    int unk20;
};
struct LogVTable
{
    void *pad[5];
    void(__cdecl *log)(void *, int, const char *, ...);
};
struct Log
{
    LogVTable *vtable;
};
extern Log *DAT_00C1D9E8;
struct FeslHandler
{
    virtual void f0();
    virtual void f1(FeslFields *, int);
};
struct Owner
{
    char pad[0x28];
    FeslHandler *unk28;
    void FUN_00425060(Param *);
    void FUN_00429F00(Param *, int);
};

void __fastcall FUN_0041F960(FeslFields *);
// Handles a request timeout and dispatches its callback if present.

struct Obj
{
    int *vftable;
    unsigned char unk4;
    char pad5[0x7F];
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    unsigned char unkA8;
    char padA9[0x0F];
    unsigned char unkB8;
    char padB9[0x24];
    unsigned char unkDD;
    Obj *Init(unsigned char flag);
};
extern int PTR_FUN_00AE1BA4;
namespace ECMemory
{
void __cdecl Free(void *p);
}

struct Part
{
    int a, b, c, d, e, f;
    __forceinline void init()
    {
        a = 0;
        b = 0;
        memset(&c, 0, 16);
    }
};
struct Record
{
    int first, early;
    char flag;
    char pad[15];
    Part p, q;
    int last;
};
struct FUN_0042A0F0
{
    int unk00;
    Record records[10];
    FUN_0042A0F0();
};
// Initializes ten records and sets the initial index to -1.

struct FeslStorage
{
    char *begin;
    char *end;
    void FUN_00425AB0(char *, char *);
    FeslStorage *FUN_0042A250(char *, char *);
};

__forceinline void eraseRange(FeslStorage *s, char *dst, char *first, char *last)
{
    if (dst != first)
    {
        memmove(dst, first, last - first + 1);
        s->end += dst - first;
    }
}

// Copies the input range into the existing buffer and adjusts its end.

class TagFieldOwner
{
  public:
    int FUN_0041FC40(const char *key);
};

namespace DirtySDK
{
void __cdecl TagFieldGetString(int field, char *out, int capacity, const char *fallback);
}

struct FeslEntry
{
    int unk0;
    const char *unk4;
};

extern FeslEntry *DAT_00BF1008[];

static __forceinline bool ReadTxn(TagFieldOwner *owner, int *buffer)
{
    int field = owner->FUN_0041FC40("TXN");
    if (field)
    {
        DirtySDK::TagFieldGetString(field, reinterpret_cast<char *>(buffer), 32, "");
        return true;
    }
    return false;
}

// Finds the entry whose name matches the TXN field.

struct Object
{
    int pad0[6];
    int type;
    void FUN_0041FE20();
    void FUN_00424690(const char *, const char *);
};
extern const char DAT_00AE31D8[];
extern const char DAT_00AE39B8[];
extern char *DAT_00BF14C0;

namespace Fesl
{

class FeslUnknown_0041CC30
{
  public:
    virtual ~FeslUnknown_0041CC30()
    {
    }
};

class FeslUnknown_00429AF0 : public FeslUnknown_0041CC30
{
  public:
    FeslUnknown_00429AF0();
    void FUN_0041F450();
    virtual ~FeslUnknown_00429AF0()
    {
        FUN_0041F450();
    }
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00428900_FUN_00428900.cpp
// FUNCTION: 0x00428900
void __fastcall FUN_00428900(State *state)
{
    Entry *end = state->unk108;
    for (Entry *p = state->unk104; p != end; ++p)
    {
        if (p->unk4C)
        {
            p->unk18 = &p->unk1C;
            p->unk4C(p);
        }
    }
    _ReadWriteBarrier();
    state->unk108 = state->unk104;
}

// From src/ThirdParty_Fesl/0x00428D60_FUN_00428D60.cpp
// FUNCTION: 0x00428D60
void __stdcall FUN_00428D60(FeslObject *out, char fav, char full, char priv, char closed, unsigned size, void *attrs,
                            const char *player, const char *game, const char *playerUid, const char *gameUid)
{
    out->Reset();
    out->unk18 = 0x4c4c5354;
    out->unk28 = 3;
    out->FUN_00424580((unsigned)"FILTER-FAV-ONLY", fav != 0);
    out->FUN_00424580((unsigned)"FILTER-NOT-FULL", full != 0);
    out->FUN_00424580((unsigned)"FILTER-NOT-PRIVATE", priv != 0);
    out->FUN_00424580((unsigned)"FILTER-NOT-CLOSED", closed != 0);
    out->FUN_00424580((unsigned)"FILTER-MIN-SIZE", size);
    if (attrs)
        (*(WriteAttrs **)attrs)[22](attrs, out, "FILTER-ATTR-U-", "");
    out->FUN_00424690("FAV-PLAYER", player);
    out->FUN_00424690("FAV-GAME", game);
    out->FUN_00424690("FAV-PLAYER-UID", playerUid);
    out->FUN_00424690("FAV-GAME-UID", gameUid);
}

// From src/ThirdParty_Fesl/0x004297C0_FUN_004297C0.cpp
// FUNCTION: 0x004297C0
FeslObj *FUN_004297C0(int param)
{
    void *mem;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        mem = DAT_00C1D9E0->vf07_Allocate(12, 0);
    else
        mem = malloc(12);
    if (mem)
        return new (mem) FeslObj(param);
    return 0;
}

// From src/ThirdParty_Fesl/0x00429AF0_FUN_00429AF0.cpp
// Scalar deleting destructor of FeslUnknown_00429AF0 (vftable 0x00AE35FC, base
// 0x00AE1944).
// FUNCTION: 0x00429AF0 Fesl::FeslUnknown_00429AF0::`scalar deleting destructor'
namespace Fesl
{
FeslUnknown_00429AF0::FeslUnknown_00429AF0()
{
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00429F00_FUN_00429F00.cpp
// FUNCTION: 0x00429F00
void Owner::FUN_00429F00(Param *p, int value)
{
    if (p)
    {
        if (p->unk38)
        {
            DAT_00C1D9E8->vtable->log(DAT_00C1D9E8, 0, "TID %i --- timeout of Block request\n", p->unk00);
            p->unk38->unk20 = value;
            p->unk04 = 2;
            return;
        }
        if (p->unk20 ? 1 : p->unk28)
        {
            FeslFields fields;
            struct Buffer
            {
                int v0;
                int v1;
                int v2;
                int v3;
                int v4;
                int v5;
                int v6;
                int v7;
                int v8;
                int v9;
                int v10;
                int v11;
                int v12;
                int v13;
                int v14;
                int v15;
                int v16;
                int v17;
                int v18;
                int v19;
                int v20;
                int v21;
                int v22;
                int v23;
                int v24;
                int v25;
                int v26;
                int v27;
                int v28;
                int v29;
                int v30;
                int v31;
                int v32;
                int v33;
                int v34;
                int v35;
                int v36;
                int v37;
                int v38;
                int v39;
                int v40;
                int v41;
                int v42;
                int v43;
                int v44;
                int v45;
                int v46;
                int v47;
                int v48;
                int v49;
                int v50;
                int v51;
                int v52;
                int v53;
                int v54;
                int v55;
                int v56;
                int v57;
                int v58;
                int v59;
                int v60;
                int v61;
                int v62;
                int v63;
            } buffer;
            fields.FUN_00424460((unsigned char *)&buffer, 0x100);
            DAT_00C1D9E8->vtable->log(DAT_00C1D9E8, 0, "TID %i --- timeout of Nonblock request\n", p->unk00);
            unk28->f1(&fields, p->unk00);
            fields.unk20 = value;
            p->FUN_00422640(&fields);
            FUN_0041F960(&fields);
            FUN_00425060(p);
            return;
        }
        DAT_00C1D9E8->vtable->log(DAT_00C1D9E8, 0, "TID %i --- ignored timeout\n", p->unk00);
        FUN_00425060(p);
    }
}

// From src/ThirdParty_Fesl/0x0042A090_FUN_0042A090.cpp
// FUNCTION: 0x0042A090
Obj *Obj::Init(unsigned char flag)
{
    unk4 = 0;
    unk88 = 0;
    unk8C = 0;
    unk90 = 0;
    unk94 = 0;
    unkB8 = 0;
    unkDD = 0;
    unk9C = 0;
    unkA0 = 0;
    unkA4 = 0;
    unkA8 = 0;
    vftable = &PTR_FUN_00AE1BA4;
    if (flag & 1)
        ECMemory::Free(this);
    return this;
}

// From src/ThirdParty_Fesl/0x0042A0F0_FUN_0042A0F0.cpp
// FUNCTION: 0x0042A0F0
FUN_0042A0F0::FUN_0042A0F0()
{
    Record *r = records;
    int count = 9;
    do
    {
        r->p.init();
        r->q.init();
        r->first = 0;
        r->flag = 0;
        r->early = 0;
        r->last = 0;
        ++r;
        --count;
    } while (count >= 0);
    unk00 = -1;
}
