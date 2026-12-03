// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/AchievementManagerListener.h"
#include <string.h>
#include "Stub.h"
#include <new>
#include "Physics/JointPrototype.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00439950.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "Fesl/TxnPacket.h"
#include <EASTL/sort.h>

struct Rec
{
    Rec *operator=(const Rec &);
};
struct Fesl43CNode
{
    Fesl43CNode *next;
    Fesl43CNode *prev;
    Rec value;
};
struct FeslIter
{
    Fesl43CNode *p;
    FeslIter(Fesl43CNode *n) : p(n)
    {
    }
    FeslIter(const FeslIter &x) : p(x.p)
    {
    }
};
struct FeslList
{
    Fesl43CNode *head;
    FeslIter erase(FeslIter, FeslIter);
    void FUN_0043AB40(Fesl43CNode *, Fesl43CNode *, Fesl43CNode *, int);
    FeslList &FUN_0043C030(const FeslList *rhs);
};
// Copies records from another list, erasing or appending the remainder.

typedef eastl::vector_map<eastl::string, eastl::string>::base_type AttributeVector;
template <> void AttributeVector::reserve(AttributeVector::size_type);
template <>
template <>
void AttributeVector::DoAssignFromIterator<const AttributeVector::value_type *>(
    const AttributeVector::value_type *, const AttributeVector::value_type *, EASTL_ITC_NS::random_access_iterator_tag);
// Copies the vector, name, and value from another object.

// Copies the sequence, text, and trailing field from another object.

struct FeslCopyObject
{
    int pad0[15];
    char text[0x20];
    int unk5C, unk60, unk64;
    Fesl::FeslDateTime dateTime;
    unsigned char unk74;
    void FUN_0043C190(const FeslCopyObject &);
    FeslCopyObject &FUN_0043C430(const FeslCopyObject &);
};

#pragma pointers_to_members(full_generality, multiple_inheritance)
class Fesl43COnlineFeatures;
typedef void (Fesl43COnlineFeatures::*MemberCallback)(void *, int);
struct List
{
    List *next;
    List *prev;
    void FUN_0043A8C0();
};
struct Fesl43CClassA
{
    void FUN_00433700(Fesl::TxnPacket *, Fesl43COnlineFeatures *, MemberCallback, int, int);
};
struct Service
{
    virtual Fesl43CClassA *request();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void fill(Fesl::TxnPacket *, int, int, int, int, int);
};
struct Manager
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
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual int *errors();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual Service *service();
};
struct Fesl43CState
{
    virtual void f0();
    virtual void f1();
    virtual int status();
};
Fesl43CState *FUN_0041E260();
int __fastcall FUN_00437650(int *, int, int);
typedef void(__thiscall *Callback)(void *, int);
void __fastcall FUN_00438090(int *, int, Callback, int);

struct Fesl43COnlineFeatures
{
    char pad0[0x84];
    List list;
    char pad8c[0x14];
    int callbacks[16];
    void FUN_0043B9A0(void *, int);
    void FUN_0043C740(int, int, int, int);
};
// Clears the list and starts a Fesl request when the service is available.

// Stand-in for the 0x64-byte records this loop walks.
struct FeslTail10
{
    int unk0;
    void FUN_0043CE70();
};

struct FeslMid0C
{
    int unk0;
    void FUN_0041CEC0(void *p, int unused);
};

struct FeslRecord
{
    char *first;     // +0x00
    int unk04;       // +0x04
    char *last;      // +0x08
    FeslMid0C mid;   // +0x0C
    FeslTail10 tail; // +0x10
    char pad[0x64 - 0x14];
};

// Walks [begin, end) of 0x64-byte records: runs the tail's method on each, then
// frees the record's buffer through its FESL allocator when it holds more than
// one byte.

extern int(__cdecl *DAT_00BF1E04)(void *, void *);
typedef bool(__cdecl *GroupOrder)(Fesl::FeslUnknown_00437050, Fesl::FeslUnknown_00437050);
template <>
void eastl::insertion_sort(eastl::list<Fesl::FeslUnknown_00437050>::iterator,
                           eastl::list<Fesl::FeslUnknown_00437050>::iterator, GroupOrder);
int FUN_004373a0(void *, void *);
bool FUN_0043CD40(Fesl::FeslUnknown_00437050, Fesl::FeslUnknown_00437050);
// Resets the callback after processing the object at offset 4.

struct Fesl43COwnerA
{
    int pad[24];
    void FUN_0043FB30();
    int *FUN_0043FD20();
};

struct FeslElem88
{
    char data[0x88];
};

struct FeslIter88
{
    FeslElem88 *ptr;
    FeslIter88(FeslElem88 *p) : ptr(p)
    {
    }
};

struct FeslTag
{
    char c;
};

void *__stdcall FUN_0041CE80(unsigned size, int unused);
FeslIter88 __cdecl FUN_0043CB70(FeslElem88 *first, FeslElem88 *last, FeslElem88 *dest, FeslTag tag);

struct FeslAllocTag
{
    char c;
};

struct FeslVec88
{
    FeslElem88 *first;
    FeslElem88 *last;
    FeslElem88 *end;
    FeslAllocTag alloc;

    FeslElem88 *FUN_0043F290(unsigned count, FeslElem88 *srcFirst, FeslElem88 *srcLast);
};

// From src/ThirdParty_Fesl/0x0043C030_FUN_0043C030.cpp
// FUNCTION: 0x0043C030
FeslList &FeslList::FUN_0043C030(const FeslList *rhs)
{
    if (this != rhs)
    {
        Fesl43CNode *a = head;
        Fesl43CNode *b = rhs->head;
        while (a != (Fesl43CNode *)this && b != (Fesl43CNode *)rhs)
        {
            a->value = b->value;
            a = a->next;
            b = b->next;
        }
        if (b == (Fesl43CNode *)rhs)
        {
            FeslIter first(a);
            FeslIter last((Fesl43CNode *)this);
            erase(first, last);
        }
        else
        {
            FUN_0043AB40((Fesl43CNode *)this, b, (Fesl43CNode *)rhs, (int)*(const FeslList *volatile *)&rhs);
        }
    }
    return *this;
}

// From src/ThirdParty_Fesl/0x0043C100_FUN_0043C100.cpp
// FUNCTION: 0x0043C100
Fesl::FeslUnknown_00439950::FeslUnknown_00439950(const FeslUnknown_00439950 &other) : displayName(other.displayName)
{
    attributes.reserve(other.attributes.size());
    attributes.assign(other.attributes.begin(), other.attributes.end());
    strcpy(name, other.name);
}

// From src/ThirdParty_Fesl/0x0043C190_FUN_0043C190.cpp
// FUNCTION: 0x0043C190
Fesl::FeslUnknown_00439950 &Fesl::FeslUnknown_00439950::operator=(const FeslUnknown_00439950 &other)
{
    attributes.reserve(other.attributes.size());
    attributes.assign(other.attributes.begin(), other.attributes.end());
    strcpy(name, other.name);
    displayName = other.displayName;
    return *this;
}

// From src/ThirdParty_Fesl/0x0043C430_FUN_0043C430.cpp
// FUNCTION: 0x0043C430
FeslCopyObject &FeslCopyObject::FUN_0043C430(const FeslCopyObject &rhs)
{
    FUN_0043C190(rhs);
    strcpy(text, rhs.text);
    unk5C = rhs.unk5C;
    unk60 = rhs.unk60;
    unk64 = rhs.unk64;
    dateTime = rhs.dateTime;
    unk74 = rhs.unk74;
    return *this;
}

// From src/ThirdParty_Fesl/0x0043C740_FUN_0043C740.cpp
// FUNCTION: 0x0043C740
void Fesl43COnlineFeatures::FUN_0043C740(int a, int b, int c, int d)
{
    List *p = &list;
    p->FUN_0043A8C0();
    p->next = p;
    p->prev = p;
    bool ready = false;
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->status() == 5)
            ready = true;
        else if (FUN_0041E260()->status() == 4)
            ready = true;
    }
    if (!ready)
    {
        int *err = reinterpret_cast<Manager *>(DAT_00C1D9E4)->errors();
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(
            callbacks, (Callback)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            ((int(__thiscall *)(int *, int))FUN_00437650)(err, -707));
        return;
    }
    Fesl::TxnPacket fields;
    reinterpret_cast<Manager *>(DAT_00C1D9E4)->service()->fill(&fields, a, b, c, d, 0);
    reinterpret_cast<Manager *>(DAT_00C1D9E4)
        ->service()
        ->request()
        ->FUN_00433700(&fields, this, &Fesl43COnlineFeatures::FUN_0043B9A0, 0, 10000);
}

// From src/ThirdParty_Fesl/0x0043F250_FUN_0043F250.cpp
// FUNCTION: 0x0043F250
void __stdcall FUN_0043F250(FeslRecord *begin, FeslRecord *end)
{
    if (begin < end)
    {
        do
        {
            begin->tail.FUN_0043CE70();
            char *buf = begin->first;
            int size = begin->last - buf;
            if (size > 1 && buf != 0)
                begin->mid.FUN_0041CEC0(buf, size);
            begin = begin + 1;
        } while (begin < end);
    }
}

// From src/ThirdParty_Fesl/0x0043F290_FUN_0043F290.cpp
// Allocates storage for count elements of 0x88 bytes and uninitialized-copies
// [srcFirst, srcLast).
// FUNCTION: 0x0043F290
FeslElem88 *FeslVec88::FUN_0043F290(unsigned count, FeslElem88 *srcFirst, FeslElem88 *srcLast)
{
    FeslElem88 *p = count ? (FeslElem88 *)((void *(__thiscall *)(FeslAllocTag *, unsigned, int))FUN_0041CE80)(
                                &alloc, count * sizeof(FeslElem88), 0)
                          : 0;
    FeslTag tag;
    FUN_0043CB70(srcFirst, srcLast, p, tag);
    return p;
}

// From src/ThirdParty_Fesl/0x0043FAD0_FUN_0043FAD0.cpp
// FUNCTION: 0x0043FAD0
void Fesl::FeslUnknown_00440040::Sort(Compare p)
{
    if (p)
        DAT_00BF1E04 = reinterpret_cast<int(__cdecl *)(void *, void *)>(p);
    eastl::insertion_sort(values.begin(), values.end(), FUN_0043CD40);
    DAT_00BF1E04 = FUN_004373a0;
}

// From src/ThirdParty_Fesl/0x0043FD20_FUN_0043FD20.cpp
// FUNCTION: 0x0043FD20
int *Fesl43COwnerA::FUN_0043FD20()
{
    FUN_0043FB30();
    return &pad[24];
}
