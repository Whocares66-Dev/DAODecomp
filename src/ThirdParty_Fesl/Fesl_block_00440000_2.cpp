// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#pragma pointers_to_members(full_generality, multiple_inheritance)
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <string.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TxnPacket.h"

// A list sentinel; 0x0043A900 frees its nodes.
struct FeslRecordList
{
    void FUN_0043A900();
    FeslRecordList *next;
    FeslRecordList *prev;
};
struct FeslContainer
{
    int pad[37];
    FeslRecordList list;
    void Init();
};

class FeslObject
{
  public:
    virtual void v0();
    virtual int Get();
};
class FeslCollection
{
  public:
    virtual void v0();
    virtual int Count();
    virtual void v2();
    virtual FeslObject *At(int);
    char pad[12];
};
class FeslContext
{
  public:
    char pad[0x60];
    FeslCollection a;
    FeslCollection b;
    char pad80[0x60];
    char *begin;
    char *end;
    void FUN_0043FB30();
    void FUN_0043B6F0();
    void FUN_00440600(int **, int *);
};
// Collects values from two collections into an allocated array.

// Find-or-insert: looks the key up with FUN_004388A0; if it is found returns
// (node, false), otherwise inserts through the member FUN_004406F0 and returns
// (new node, true). Returns the pair via a hidden buffer.

struct Range;
struct FUN_00438690_Obj;

struct Fesl4402Pair
{
    FUN_00438690_Obj *first;
    bool second;
};

bool FUN_00438210(const Range *a, const Range *b);
FUN_00438690_Obj *FUN_004388A0(FUN_00438690_Obj *head, FUN_00438690_Obj *end, const Range *key, unsigned char flag);

struct Fesl4402Obj
{
    FUN_00438690_Obj *head; // +0
    FUN_00438690_Obj *end;  // +4
    char pad8[8];
    unsigned char flag10; // +0x10

    FUN_00438690_Obj *FUN_004406F0(FUN_00438690_Obj *pos, const Range *key);
    Fesl4402Pair FUN_004408B0(const Range *key);
};

// Copy-assigns a range of 100-byte elements (std::copy of an element type),
// returns the end of the destination.
struct Input;
struct Sub50
{
    char pad[0x10];
    Sub50 *FUN_0043FD80(const Sub50 *other);
};
struct Fesl4402Owner
{
    char pad[0x3c];
    Fesl4402Owner *FUN_0043C190(const Input *other);
};
struct Elem
{
    char *first;
    char *last;
    int unk8;
    int unkC;
    Fesl4402Owner owner; // 0x10
    int payloadSize;
    Sub50 sub; // 0x50
    char flag; // 0x60
    char pad3[3];

    Elem *FUN_0042A250(char *first, char *last);
};

// Initializes a fields buffer and submits a request with callbacks.

// From src/ThirdParty_Fesl/0x00440430_FUN_00440430.cpp
// FUNCTION: 0x00440430
void FeslContainer::Init()
{
    FeslRecordList *p = &list;
    p->FUN_0043A900();
    p->next = p;
    p->prev = p;
}

// From src/ThirdParty_Fesl/0x00440600_FUN_00440600.cpp
// FUNCTION: 0x00440600
void FeslContext::FUN_00440600(int **out, int *count)
{
    FUN_0043FB30();
    FUN_0043B6F0();
    *count = (end - begin) / 100;
    int *result = (int *)Fesl::Allocator::GetInstance()->vf07_Allocate(*count * 4, 2);
    int i = 0;
    for (; i < a.Count(); ++i)
        result[i] = a.At(i)->Get();
    int j = 0;
    for (; j < b.Count(); ++j)
        result[i + j] = b.At(j)->Get();
    *out = result;
}

// From src/ThirdParty_Fesl/0x004408B0_FUN_004408B0.cpp
// FUNCTION: 0x004408B0
Fesl4402Pair Fesl4402Obj::FUN_004408B0(const Range *key)
{
    Fesl4402Pair r;
    FUN_00438690_Obj *last = end;
    FUN_00438690_Obj *node = FUN_004388A0(head, last, key, flag10);
    if (node != last)
    {
        if (!FUN_00438210(key, reinterpret_cast<const Range *>(node)))
        {
            r.first = node;
            r.second = false;
            return r;
        }
    }
    r.first = FUN_004406F0(node, key);
    r.second = true;
    return r;
}

// From src/ThirdParty_Fesl/0x00440A60_FUN_00440A60.cpp
// FUNCTION: 0x00440A60
Elem *FUN_00440A60(Elem *src, Elem *srcEnd, Elem *dst)
{
    if (src != srcEnd)
    {
        int *d = &dst->payloadSize;
        int *s = &src->payloadSize;
        do
        {
            if (src != dst)
                dst->FUN_0042A250(src->first, (char *)s[-0x12]);
            ((Fesl4402Owner *)(d - 15))->FUN_0043C190((const Input *)(s - 15));
            *d = *s;
            ((Sub50 *)(d + 1))->FUN_0043FD80((Sub50 *)(s + 1));
            *((char *)(d + 5)) = *((char *)(s + 5));
            ++dst;
            ++src;
            d += 25;
            s += 25;
        } while (src != srcEnd);
    }
    return dst;
}

// From src/ThirdParty_Fesl/0x00441FE0_FUN_00441FE0.cpp
// FUNCTION: 0x00441FE0
void Fesl::AchievementManagerImpl::FUN_00441FE0()
{
    int buffer[32];
    TxnPacket fields(reinterpret_cast<unsigned char *>(buffer), 128);
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->FUN_004260E0(&fields, 0, 0, 0);
    void (AchievementManagerImpl::*m)(TxnPacket *, int) = &AchievementManagerImpl::FUN_00441B90;
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    TransactorImpl *req = reinterpret_cast<TransactorImpl *>(service->vf00());
    req->FUN_004305B0(&fields, MemberCallback(this, m), 0, 10000);
}
