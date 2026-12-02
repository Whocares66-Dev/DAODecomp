// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <new>
#include <intrin.h>
#include "Fesl/Allocator.h"
#include "Fesl/FeslUnknown_00426A80.h"

extern char *DAT_00BF1988;
class FeslBuf
{
  public:
    void Reset();
};
class FeslObject : public FeslBuf
{
  public:
    char pad[0x18];
    unsigned unk18;
    void FUN_00424580(const char *, unsigned);
    void FUN_00424690(const char *, const char *);
};
struct FeslOwnerId
{
    unsigned lo, hi, type;
};
// Builds an achievement request in a Fesl object.

// Fills a Fesl SRTH request with LID/GID/PORT and, when the local address is
// known, INT-PORT/INT-IP.
namespace DirtySDK
{
int __cdecl NetConnStatus(int selector, int value, void *buffer, int length);
}

struct Logger
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void output(const char *);
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual bool enabled();
};
extern Logger *DAT_00C1D9E8;
extern Fesl::Allocator *DAT_00C1D9E0;
namespace DirtySDK
{
int TagFieldGetDelim(unsigned char *, unsigned char *, int, unsigned char *);
}

struct Wrapper
{
    char *begin;
    char *end;
    char *limit;
    char *unkC;
    char *initial;
    void FUN_0042ECE0(const char *);
};
char **__fastcall FUN_0042E6E0(char **, void *, const char *, const char *);
typedef char **(__thiscall *Append)(Wrapper *, const char *, const char *);
struct Buffers
{
    int lineData[64];
    int tempData[96];
};
// Formats a FESL message for logging.

#pragma intrinsic(_ReadWriteBarrier)
struct FeslTransactionSlot
{
    int unk0[23];
    __forceinline FeslTransactionSlot()
    {
        memset(unk0 + 4, 0, 16);
        memset(unk0 + 10, 0, 16);
        Clear();
    }
    __forceinline void Clear()
    {
        unk0[1] = 0;
        unk0[0] = 0;
        unk0[14] = 0;
        unk0[15] = 0;
        unk0[20] = 0;
        unk0[21] = 0;
        unk0[19] = 0;
        unk0[8] = 0;
        unk0[9] = 0;
        _ReadWriteBarrier();
        memset(unk0 + 10, 0, 16);
        unk0[2] = 0;
        unk0[3] = 0;
        memset(unk0 + 4, 0, 16);
        unk0[22] = 0;
    }
};
void __fastcall FUN_00426F60(int *);
void FUN_0042EE30();
typedef void(__thiscall *Insert)(void *, FeslTransactionSlot *, FeslTransactionSlot *);
// Appends unk0 default-initialized element to the container.

extern "C" int __cdecl printf(const char *, ...);
struct FeslData
{
    int unk0, unk4, unk8, unkC;
    char unk10;
    void *unk14;
    int unk18;
    short unk1C;
};
extern void *PTR_FUN_00ae19d0;
struct FeslObject;
struct FeslCallback;
struct FeslFilter
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual char f10(FeslObject *);
};
struct FeslAllocator
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8(int, int);
};
extern FeslAllocator *DAT_00c1d9e0;
extern unsigned char FUN_004208C0(FeslData *, FeslObject *);
extern void FUN_0042F070(FeslData *, int);
extern int FUN_0042F420(FeslObject *, int, FeslCallback *);
struct FeslOwner
{
    char pad0[0x24];
    FeslCallback *callback;
    FeslFilter *filter;
    char pad2C[0x3398];
    int count;
    int FUN_00424F10(const FeslObject &);
    int FUN_00429C00(FeslObject *);
    int FUN_0042FB90(FeslObject *, int);
};
// Processes an object through the filter or callback and queues it when needed.

void *__stdcall FUN_0042A320(int count);
void __fastcall FUN_004215A0(void *owner, void *, void *storage, int capacity);

struct FeslArray
{
    int *first;
    int *last;
    int *end;

    void FUN_0042FD90(int *position, const int *value);
};

// Both allocator calls receive the array in ECX and the remaining arguments on
// the stack.
typedef void *(__thiscall *Allocate)(FeslArray *, int);
typedef void(__thiscall *Release)(FeslArray *, void *, int);

// Inserts one element, adjusting an aliased source before shifting the tail.

namespace Fesl
{

class FeslUnknown_00429940
{
  public:
    FeslUnknown_00429940();
    virtual ~FeslUnknown_00429940();

    static void operator delete(void *p)
    {
        if (DAT_00C1D9E0 == 0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0 != 0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
};
} // namespace Fesl

// From src/ThirdParty_Fesl/0x0042C9B0_FUN_0042C9B0.cpp
// FUNCTION: 0x0042C9B0
void __stdcall FUN_0042C9B0(FeslObject *obj, const char *session, FeslOwnerId *owner, const char **achievements,
                            unsigned count)
{
    int storage[16];
    char *buf = (char *)storage;
    char *txn = DAT_00BF1988;
    obj->Reset();
    obj->unk18 = 0x6773756d;
    obj->FUN_00424690("TXN", txn);
    obj->FUN_00424690("sessionId", session);
    obj->FUN_00424580("ownerType", owner->type);
    sprintf(buf, "%I64d", *(__int64 *)&owner->lo);
    obj->FUN_00424690("ownerId", buf);
    obj->FUN_00424580("achievements.[]", count);
    for (unsigned i = 0; i < count; ++i)
    {
        sprintf(buf, "achievements.%d", i);
        obj->FUN_00424690(buf, achievements[i]);
    }
}

// From src/ThirdParty_Fesl/0x0042E1A0_FUN_0042E1A0.cpp
// Scalar deleting destructor of FeslUnknown_00429940 (vftable 0x00AE4124; calls
// 0x00429940).
// FUNCTION: 0x0042E1A0 Fesl::FeslUnknown_00429940::`scalar deleting destructor'
namespace Fesl
{
FeslUnknown_00429940::FeslUnknown_00429940()
{
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x0042F070_FUN_0042F070.cpp
// FUNCTION: 0x0042F070
void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *prefix)
{
    if (!DAT_00C1D9E8 || !DAT_00C1D9E8->enabled())
        return;
    struct
    {
        Wrapper w;
        Buffers b;
    } local;
    local.w.initial = ((char *)local.b.lineData);
    local.w.end = ((char *)local.b.lineData);
    local.w.begin = ((char *)local.b.lineData);
    local.w.limit = ((char *)local.b.tempData);
    ((char *)local.b.lineData)[0] = 0;
    if (prefix)
    {
        sprintf(((char *)local.b.tempData), "%s ", prefix);
        ((Append)FUN_0042E6E0)(&local.w, ((char *)local.b.tempData),
                               ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    if (packet->subtype & 0x80000000)
    {
        if (packet->subtype & 0x40000000)
            local.w.FUN_0042ECE0("req ");
        else
            local.w.FUN_0042ECE0("res ");
    }
    char a = (char)((int)packet->type >> 24), c = (char)((int)packet->type >> 16), d = (char)((int)packet->type >> 8),
         e = (char)packet->type;
    if (isprint(a) && isprint(c) && isprint(d) && isprint(e))
    {
        sprintf(((char *)local.b.tempData), "%c%c%c%c ", a, c, d, e);
        local.w.FUN_0042ECE0(((char *)local.b.tempData));
    }
    else
    {
        sprintf(((char *)local.b.tempData), "0x%02x%02x%02x%02x ", a, c, d, e);
        ((Append)FUN_0042E6E0)(&local.w, ((char *)local.b.tempData),
                               ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    if (packet->subtype)
    {
        sprintf(((char *)local.b.tempData), "0x%08x ", packet->subtype);
        ((Append)FUN_0042E6E0)(&local.w, ((char *)local.b.tempData),
                               ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
    }
    ((Append)FUN_0042E6E0)(&local.w, "{", "{" + 1);
    unsigned char *p = (unsigned char *)packet->payload;
    unsigned char *value = (unsigned char *)(((char *)local.b.tempData) + 256);
    bool first = true;
    int n = DirtySDK::TagFieldGetDelim(p, value, 128, (unsigned char *)"");
    while (n)
    {
        sprintf(((char *)local.b.tempData), "%s%.127s", first ? "" : ", ", value);
        if ((unsigned)(local.w.end - local.w.begin + strlen(((char *)local.b.tempData))) >=
            (unsigned)(local.w.limit - local.w.begin - 1))
        {
            DAT_00C1D9E8->output(local.w.begin);
            if (local.w.begin != local.w.end)
            {
                *local.w.begin = 0;
                local.w.end = local.w.begin;
            }
        }
        ((Append)FUN_0042E6E0)(&local.w, ((char *)local.b.tempData),
                               ((char *)local.b.tempData) + strlen(((char *)local.b.tempData)));
        p += n;
        if (*p == '\n')
        {
            ++p;
            first = false;
        }
        else
            first = true;
        n = DirtySDK::TagFieldGetDelim(p, value, 128, (unsigned char *)"");
    }
    ((Append)FUN_0042E6E0)(&local.w, "}\n", "}\n" + 2);
    DAT_00C1D9E8->output(local.w.begin);
    if (local.w.limit - local.w.begin > 1)
    {
        char *allocated = local.w.begin;
        if (allocated && allocated != local.w.initial)
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(allocated, 0);
            else
                free(allocated);
        }
    }
}

// From src/ThirdParty_Fesl/0x0042F740_FUN_0042F740.cpp
// FUNCTION: 0x0042F740
void __fastcall FUN_0042F740(FeslTransactionSlot **p)
{
    FeslTransactionSlot *end = p[1];
    if (end < p[2])
    {
        p[1] = end + 1;
        if (end)
            end->Clear();
        return;
    }
    FeslTransactionSlot value;
    ((Insert)&FUN_0042EE30)(p, end, &value);
    FUN_00426F60((int *)&value);
}

// From src/ThirdParty_Fesl/0x0042FB90_FUN_0042FB90.cpp
// FUNCTION: 0x0042FB90
int FeslOwner::FUN_0042FB90(FeslObject *obj, int arg)
{
    if (filter->f10(obj))
    {
        FeslData data;
        data.unk0 = 0;
        data.unk4 = 0;
        data.unk8 = 0;
        data.unkC = 0;
        data.unk10 = 0;
        data.unk14 = &PTR_FUN_00ae19d0;
        data.unk18 = 0;
        data.unk1C = 0;
        unsigned char allocated = FUN_004208C0(&data, obj);
        FUN_0042F070(&data, arg);
        if (allocated)
        {
            if (!DAT_00c1d9e0)
                printf("no FESL allocator defined\n");
            DAT_00c1d9e0->f8(data.unk8, 2);
        }
        return FUN_00429C00(obj);
    }
    if (count)
        return FUN_00424F10(*obj);
    if (FUN_0042F420(obj, arg, callback) < 0)
        return FUN_00424F10(*obj);
    return 0;
}
