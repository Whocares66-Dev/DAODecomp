// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include "Stub.h"
#include <new>
#include "Physics/JointPrototype.h"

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
namespace Fesl
{
class FeslDateTime
{
  public:
    void FUN_00438560(Fesl43CNode *, Fesl43CNode *, Fesl43CNode *, int);
};
} // namespace Fesl
struct FeslList
{
    Fesl43CNode *head;
    FeslIter erase(FeslIter, FeslIter);
    void FUN_0043AB40(Fesl43CNode *, Fesl43CNode *, Fesl43CNode *, int);
    FeslList &FUN_0043C030(const FeslList *rhs);
};
// Copies records from another list, erasing or appending the remainder.

extern void *DAT_00AE56F8;
namespace Physics
{
class Fesl43CMemoryReadStream
{
  public:
    int pad[2];
    void vfunction8(const char *);
};
} // namespace Physics
struct Elem
{
    int data[8];
};
struct Vec
{
    Elem *first;
    Elem *last;
    Elem *end;
    Physics::Fesl43CMemoryReadStream alloc;
    __forceinline Vec()
    {
        first = 0;
        last = 0;
        end = 0;
        alloc.vfunction8("EASTL vector");
        ((Stub *)&alloc)->NoOp_4("EASTL vector_map");
    }
    void FUN_00439D00(int);
    void FUN_0043ADA0(Elem *, Elem *, void *);
};
struct FeslObject
{
    void *vtable;
    Vec vec;
    char name[32];
    int value;
    FeslObject(const FeslObject *);
};
// Copies the vector, name, and value from another object.

struct Fesl43CInput
{
    int unk00;
    int first;
    int last;
    int unk0C[3];
    char text[0x20];
    int unk38;
};

struct Helper
{
    void FUN_00439D00(int count);
    void FUN_0043ADA0(int first, int last, const Fesl43CInput *owner);
};

struct Fesl43COwner
{
    int unk00;
    Helper helper;
    int pad08[4];
    char text[0x20];
    int unk38;
    Fesl43COwner *FUN_0043C190(const Fesl43CInput *other);
};

// Copies the sequence, text, and trailing field from another object.

struct FeslDateTime
{
    int a, b, c;
    FeslDateTime &operator=(const FeslDateTime &);
};
struct FeslCopyObject
{
    int pad0[15];
    char text[0x20];
    int unk5C, unk60, unk64;
    FeslDateTime dateTime;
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
struct FeslFields
{
    int data[16];
};
struct Fesl43CType
{
    int data[16];
    Fesl43CType();
};
struct Fesl43CClass
{
    void Init();
};
struct Fesl43CClassA
{
    void FUN_00433700(FeslFields *, Fesl43COnlineFeatures *, MemberCallback, int, int);
};
struct Service
{
    virtual Fesl43CClassA *request();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void fill(FeslFields *, int, int, int, int, int);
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
extern Manager *DAT_00C1D9E4;
Fesl43CState *FUN_0041E260();
int __fastcall FUN_00437650(int *, int, int);
typedef void(__thiscall *Callback)(void *, int);
void __fastcall FUN_00438090(int *, int, Callback, int);
void FUN_00431FE0();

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

struct Fesl43CFeslList
{
    int unk0, unk4, allocator;
    void FUN_0043A8C0() throw();
    __forceinline ~Fesl43CFeslList() throw()
    {
        FUN_0043A8C0();
    }
};

class Fesl43CFeslBase
{
  public:
    virtual ~Fesl43CFeslBase() throw()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(const char *) = 0;
    virtual void *vf0C(int) = 0;
    virtual void vf10(void *) = 0;
};

class Fesl43CFeslBaseA
{
  public:
    virtual ~Fesl43CFeslBaseA() throw()
    {
    }
    virtual const char *vf04() const = 0;
    virtual int vf08() = 0;
    virtual void *vf0C() = 0;
    virtual bool vf10(char *, char *, unsigned int) = 0;
    virtual void vf14() = 0;
    virtual void vf18(int) = 0;
    virtual void vf1C() = 0;
};

class Fesl43CFeslSub : public Fesl43CFeslBase
{
  public:
    virtual ~Fesl43CFeslSub() throw()
    {
    }
    virtual int vf04();
    virtual void *vf08(const char *);
    virtual void *vf0C(int);
    virtual void vf10(void *);
    Fesl43CFeslList unk4;
};

// Scalar deleting destructor of a Fesl class (vftable 0x00AE5738) owning a
// sub-object at +0x24 with a list at +0x28.
class Fesl43CFesl : public Fesl43CFeslBaseA
{
  public:
    Fesl43CFesl();
    virtual ~Fesl43CFesl() throw()
    {
    }
    virtual const char *vf04() const;
    virtual int vf08();
    virtual void *vf0C();
    virtual bool vf10(char *, char *, unsigned int);
    virtual void vf14();
    virtual void vf18(int);
    virtual void vf1C();
    virtual void vf20();
    int unk4[8];
    Fesl43CFeslSub unk24;
};

Fesl43CFesl::Fesl43CFesl()
{
}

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

struct Fesl43CRef
{
    void *p;
    __forceinline Fesl43CRef(void *v) : p(v)
    {
    }
    __forceinline Fesl43CRef(const Fesl43CRef &v) : p(v.p)
    {
    }
};
namespace Fesl
{
struct FeslDate
{
    int unk0;
    void *unk4;
    static void __cdecl FeslDate_Constructor_or_Destructor(Fesl43CRef, Fesl43CRef, void (*)());
    void FUN_0043FAD0(void *);
};
} // namespace Fesl
extern void (*DAT_00BF1E04)();
void FUN_004373a0();
void FUN_0043cd40();
// Resets the callback after processing the object at offset 4.

struct Fesl43COwnerA
{
    int pad[24];
    void FUN_0043FB30();
    int *FUN_0043FD20();
};

// Scalar deleting destructor of Fesl43CFeslA (vftable 0x00AE570C, base
// 0x00AE1C00).

struct Fesl43CFeslListA
{
    void FUN_0043A8C0();
    __forceinline ~Fesl43CFeslListA()
    {
        FUN_0043A8C0();
    }
    int unk0;
    int unk4;
    int unk8;
};

struct Fesl43CFeslListInterface
{
    virtual ~Fesl43CFeslListInterface()
    {
    }
    virtual int vf04() = 0;
    virtual void *vf08(const char *) = 0;
    virtual void *vf0C(int) = 0;
    virtual void vf10(void *) = 0;
};

struct Fesl43CFeslA : Fesl43CFeslListInterface
{
    Fesl43CFeslA()
    {
    }
    virtual ~Fesl43CFeslA()
    {
    }
    virtual int vf04();
    virtual void *vf08(const char *);
    virtual void *vf0C(int);
    virtual void vf10(void *);
    Fesl43CFeslListA list;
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

// From src/ThirdParty_Fesl/0x0043C0A0_FUN_0043C0A0.cpp
// Destroys the owned list via FUN_0043A8C0, restores base vftable 0x00AE1C00,
// and frees if bit 0 is set.
// FUNCTION: 0x0043C0A0 Fesl43CFeslA::`scalar deleting destructor'
Fesl43CFeslA *Emit_0043C0A0()
{
    return new Fesl43CFeslA;
}

// From src/ThirdParty_Fesl/0x0043C100_FUN_0043C100.cpp
// FUNCTION: 0x0043C100
FeslObject::FeslObject(const FeslObject *other) : vtable(&DAT_00AE56F8)
{
    value = other->value;
    vec.FUN_00439D00(other->vec.last - other->vec.first);
    vec.FUN_0043ADA0(other->vec.first, other->vec.last, (void *)(FeslObject *volatile &)other);
    strcpy(name, other->name);
}

// From src/ThirdParty_Fesl/0x0043C190_FUN_0043C190.cpp
// FUNCTION: 0x0043C190
Fesl43COwner *Fesl43COwner::FUN_0043C190(const Fesl43CInput *other)
{
    helper.FUN_00439D00((other->last - other->first) >> 5);
    helper.FUN_0043ADA0(other->first, other->last, (const Fesl43CInput *volatile &)other);
    strcpy(text, other->text);
    unk38 = other->unk38;
    return this;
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
        int *err = DAT_00C1D9E4->errors();
        ((void(__thiscall *)(int *, Callback, int))FUN_00438090)(
            callbacks, (Callback)FUN_00431FE0, ((int(__thiscall *)(int *, int))FUN_00437650)(err, -707));
        return;
    }
    Fesl43CType storage;
    FeslFields &fields = *(FeslFields *)&storage;
    DAT_00C1D9E4->service()->fill(&fields, a, b, c, d, 0);
    DAT_00C1D9E4->service()->request()->FUN_00433700(&fields, this, &Fesl43COnlineFeatures::FUN_0043B9A0, 0, 10000);
    ((Fesl43CClass *)&fields)->Init();
}

// From src/ThirdParty_Fesl/0x0043CE30_FUN_0043CE30.cpp
// FUNCTION: 0x0043CE30 Fesl43CFesl::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x0043CEF0_FUN_0043CEF0.cpp
// FUNCTION: 0x0043CEF0
Physics::JointPrototype *Physics::JointPrototype::ScalarDeletingDtor(unsigned flags)
{
    this->JointPrototype::~JointPrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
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
void Fesl::FeslDate::FUN_0043FAD0(void *p)
{
    if (p)
        DAT_00BF1E04 = (void (*)())p;
    FeslDate_Constructor_or_Destructor(Fesl43CRef(unk4), Fesl43CRef(&unk4), FUN_0043cd40);
    DAT_00BF1E04 = FUN_004373a0;
}

// From src/ThirdParty_Fesl/0x0043FB10_FUN_0043FB10.cpp
// FUNCTION: 0x0043FB10
int __fastcall FUN_0043FB10(int param_1)
{
    int count = 0;
    int *node = *(int **)(param_1 + 4);
    while (node != (int *)(param_1 + 4))
    {
        ++count;
        node = (int *)*node;
    }
    return count;
}

// From src/ThirdParty_Fesl/0x0043FD20_FUN_0043FD20.cpp
// FUNCTION: 0x0043FD20
int *Fesl43COwnerA::FUN_0043FD20()
{
    FUN_0043FB30();
    return &pad[24];
}
