// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include <string.h>
#include <new>
#include "Physics/JointPrototype.h"

struct FeslKey
{
    int a, b;
};
struct FeslEntry
{
    virtual void unk00();
    virtual const char *unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual FeslKey *unk10();
};
struct FeslNode
{
    FeslNode *next;
    FeslNode *prev;
    FeslEntry entry;
};
struct FeslContainer
{
    int unk0;
    FeslNode head;
    FeslEntry *FUN_00438300(const char *, int, int);
};
// Finds the entry with the given key and name in the list.

struct Arg
{
    void *p;
    __forceinline Arg(void *v) : p(v)
    {
    }
    __forceinline Arg(const Arg &a) : p(a.p)
    {
    }
};
struct Obj
{
    int pad;
    void *unk4;
    void FUN_004383A0(void *param);
};
extern void (*PTR_FUN_00BF1E0C)();
extern void FUN_00437BB0();
extern void FUN_00437500();
extern void FUN_00437E70(Arg, Arg, void (*)());
// Updates the callback while processing the field at offset 4.

namespace Fesl
{
class FeslDate
{
  public:
    static int vftable;
};
} // namespace Fesl
class Data
{
  public:
    void FUN_0041CEC0(void *, int);
};
struct Node
{
    Node *next;
    int pad4[5];
    volatile int unk18;
    int pad1C[2];
    volatile int unk24;
};
class List
{
  public:
    Node *next;
    int pad4;
    Data data;
    ~List();
};
// Resets the embedded date objects and releases each node in the circular list.

namespace Physics
{
class MemoryReadStream
{
  public:
    // 0x0041CE70 Physics::MemoryReadStream::vfunction8: one stack argument (a
    // pointer)
    void vfunction8(const void *p);
};
} // namespace Physics

// Stand-in for a 0x10-byte sub-object: three ints and a stream at +0xc.
struct FUN_00438690_Sub
{
    int unk0, unk4, unk8;
    Physics::MemoryReadStream s;
    // 0x00433270 FUN_00433270: two stack arguments (pointer, size), returns
    // nothing
    void FUN_00433270(void *p, unsigned n);
};

// Stand-in for the object this function fills (size 0x20).
struct FUN_00438690_Obj
{
    FUN_00438690_Sub a;
    FUN_00438690_Sub b;
    // FUN_00438690 itself
    FUN_00438690_Obj *FUN_00438690(int *param);
};

struct Record
{
    int begin, end;
    int unk8[23];
};
struct Key
{
    int begin;
    int end;
};

int __cdecl memcmp(void *a, void *b, unsigned int count);

// Finds the lower bound of a byte string in sorted 100-byte records.

struct FeslContext
{
    void FUN_0042E390(int);
};
struct Service
{
    virtual FeslContext *Get();
};
struct Manager
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5c();
    virtual Service *Get();
};
extern Manager *DAT_00C1D9E4;

struct ListNode
{
    void *next;
};
void __fastcall FUN_00438500(ListNode *list) throw();

struct BaseA
{
    virtual void a0();
    virtual ~BaseA() throw()
    {
    }
    int padA[30];
};
struct BaseB1
{
    virtual void b0();
    virtual ~BaseB1() throw()
    {
    }
};
struct BaseB2 : BaseB1
{
    ListNode list;
    virtual void b0();
    virtual ~BaseB2() throw()
    {
        FUN_00438500(&list);
    }
};
struct Derived : BaseA
{
    BaseB2 member;
    virtual void a0();
    virtual ~Derived() throw();
};

// Unregisters the object from the Fesl context, then destroys its list.

typedef struct
{
    int unk0[30];
    void FUN_00438FB0();
} FeslValue;
extern int(__cdecl *PTR_FUN_00BF1E00)(FeslValue *, FeslValue *);
// Compares two values and releases their contents.

typedef struct
{
    int data[36];
    void FUN_004392B0();
} Entry;
extern int (*DAT_00BF1E08)(const void *, const void *);
// Compares two entries and releases their contents.

struct Elem
{
    int data[8];
};
void *__stdcall FUN_0041CE80(unsigned, int);
void __stdcall FUN_0041CEC0(void *, int);
void __stdcall FUN_00438ED0(Elem *, Elem *);
struct Allocator
{
};
struct FeslArray;

// These stateless callees ignore ECX, but the original calls still pass the
// allocator or container there. Preserve that call-site ABI without changing
// their already-matched free-function declarations.
typedef void *(__thiscall *AllocateCall)(Allocator *, unsigned, int);
typedef void(__thiscall *DeallocateCall)(Allocator *, void *, int);
typedef void(__thiscall *DestroyRangeCall)(FeslArray *, Elem *, Elem *);
struct Iterator
{
    Elem *p;
    Iterator(const Iterator &);
};
Iterator FUN_00438A30(Elem *, Elem *, Elem *, unsigned);
struct FeslArray
{
    Elem *first;
    Elem *last;
    Elem *end;
    Allocator allocator;
    void FUN_00439D00(unsigned n);
};
// Grows the storage and copies its elements.

namespace Fesl
{
class FeslDateTime
{
  public:
    FeslDateTime &operator=(const FeslDateTime &rhs);
    unsigned char d[0x10];
};
} // namespace Fesl

struct Sub68
{
    int a;
    void FUN_00438DF0(const Sub68 *rhs);
};

struct Rec
{
    int unk0;
    char a[32];
    char b[32];
    int f44, f48, f4C, f50, f54;
    Fesl::FeslDateTime dt;
    Sub68 s;
    Rec *operator=(const Rec &rhs);
};

// Copies a record: two 32-byte arrays, five ints, a FeslDateTime and a
// sub-object.

struct FeslAllocTag
{
    int unk;
    void FUN_0041CE70(const FeslAllocTag *);
};
struct FeslStorage
{
    char *begin;
    char *current;
    FeslStorage *FUN_0042A250(char *, char *);
};
struct FeslBuffer : FeslStorage
{
    char *end;
    FeslAllocTag allocTag;
    void FUN_00433270(const char *, const char *);
    __forceinline FeslBuffer(const FeslBuffer &o)
    {
        begin = 0;
        current = 0;
        end = 0;
        allocTag.FUN_0041CE70(&o.allocTag);
        FUN_00433270(o.begin, o.current);
    }
};
struct FeslVecAlloc
{
    void *FUN_0041CE80(unsigned bytes, int flags);
    void FUN_0041CEC0(void *data, int bytes);
};
struct FeslIter
{
    FeslBuffer *p;
    __forceinline FeslIter()
    {
    }
    __forceinline FeslIter(FeslBuffer *x) : p(x)
    {
    }
    __forceinline FeslBuffer *base() const
    {
        return p;
    }
};
struct FeslFalseType
{
    __forceinline FeslFalseType()
    {
    }
};
FeslIter FUN_00438AC0(FeslIter first, FeslIter last, FeslIter dest, FeslFalseType)
{
    FeslIter cur = dest;
    for (; first.p != last.p; ++first.p, ++cur.p)
        ::new ((void *)cur.p) FeslBuffer(*first.p);
    return cur;
}
static __forceinline FeslIter ucopy(FeslIter f, FeslIter l, FeslIter d)
{
    return FUN_00438AC0(f, l, d, FeslFalseType());
}
FeslBuffer *__cdecl FUN_00438B20(FeslBuffer *first, FeslBuffer *last, FeslBuffer *dest);
namespace eastl
{
template <class T> struct vector
{
    T *mpBegin;
    T *mpEnd;
    T *mpCapacity;
    FeslVecAlloc mAllocator;
    void FUN_00438650(T *, T *);
    void FUN_0043A9E0(FeslIter position, const T &value);
};
} // namespace eastl

// From src/ThirdParty_Fesl/0x00438300_FUN_00438300.cpp
// FUNCTION: 0x00438300
FeslEntry *FeslContainer::FUN_00438300(const char *name, int a, int b)
{
    if (!name || !*name)
        return 0;
    for (FeslNode *p = head.next; p != &head; p = p->next)
    {
        FeslEntry *entry = &p->entry;
        volatile FeslKey *key = entry->unk10();
        if (key->a == a && key->b == b && strcmp(name, entry->unk04()) == 0)
            return &p->entry;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x004383A0_FUN_004383A0.cpp
// FUNCTION: 0x004383A0
void Obj::FUN_004383A0(void *param)
{
    if (param)
        PTR_FUN_00BF1E0C = (void (*)())param;
    FUN_00437E70(Arg(unk4), Arg(&unk4), FUN_00437BB0);
    PTR_FUN_00BF1E0C = FUN_00437500;
}

// From src/ThirdParty_Fesl/0x004384C0_FUN_004384C0.cpp
// FUNCTION: 0x004384C0
List::~List()
{
    Node *node = next;
    if (node != (Node *)this)
    {
        Node *old;
        do
        {
            old = node;
            node = node->next;
            old->unk24 = (int)&Fesl::FeslDate::vftable;
            old->unk18 = (int)&Fesl::FeslDate::vftable;
            data.FUN_0041CEC0(old, 0x78);
        } while (node != (Node *)this);
    }
}

// From src/ThirdParty_Fesl/0x00438690_FUN_00438690.cpp
// FUNCTION: 0x00438690
FUN_00438690_Obj *FUN_00438690_Obj::FUN_00438690(int *param)
{
    a.unk0 = 0;
    a.unk4 = 0;
    a.unk8 = 0;
    a.s.vfunction8((char *)param + 0xc);
    a.FUN_00433270((void *)param[0], param[1]);
    FUN_00438690_Sub *pb = &b;
    pb->unk0 = 0;
    pb->unk4 = 0;
    pb->unk8 = 0;
    pb->s.vfunction8((char *)param + 0x1c);
    pb->FUN_00433270((void *)param[4], param[5]);
    return this;
}

// From src/ThirdParty_Fesl/0x00438970_FUN_00438970.cpp
// FUNCTION: 0x00438970
Record *FUN_00438970(Record *first, Record *last, Key *key)
{
    int count = last - first;
    if (count > 0)
    {
        int b = key->begin;
        int e = key->end;
        int length = e - b;
        while (count > 0)
        {
            int half = count >> 1;
            Record *mid = first + half;
            int a = *(int *)mid;
            int mlen = mid->end - a;
            int *pn = (length < mlen) ? &length : &mlen;
            int c = memcmp((void *)a, (void *)b, *pn);
            if (c == 0)
            {
                if (mlen < length)
                    c = -1;
                else
                    c = (mlen > length);
            }
            if (c < 0)
            {
                first = mid + 1;
                count = count + (-1 - half);
            }
            else
            {
                count = half;
            }
        }
    }
    return first;
}

// From src/ThirdParty_Fesl/0x004392B0_FUN_004392B0.cpp
// FUNCTION: 0x004392B0
Derived::~Derived() throw()
{
    Service *s = DAT_00C1D9E4->Get();
    if (s && s->Get())
    {
        Service *s2 = DAT_00C1D9E4->Get();
        FeslContext *c = s2 ? s2->Get() : 0;
        c->FUN_0042E390((int)this);
    }
}

// From src/ThirdParty_Fesl/0x004395A0_FUN_004395A0.cpp
// FUNCTION: 0x004395A0
bool FUN_004395A0(FeslValue a, FeslValue b)
{
    bool result = PTR_FUN_00BF1E00(&a, &b) < 0;
    a.FUN_00438FB0();
    b.FUN_00438FB0();
    return result;
}

// From src/ThirdParty_Fesl/0x004395E0_FUN_004395E0.cpp
// FUNCTION: 0x004395E0
bool FUN_004395E0(Entry a, Entry b)
{
    bool result = DAT_00BF1E08(&a, &b) < 0;
    a.FUN_004392B0();
    b.FUN_004392B0();
    return result;
}

// From src/ThirdParty_Fesl/0x00439620_FUN_00439620.cpp
// FUNCTION: 0x00439620
Physics::JointPrototype *Physics::JointPrototype::ScalarDeletingDtor(unsigned flags)
{
    this->JointPrototype::~JointPrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_Fesl/0x00439D00_FUN_00439D00.cpp
// FUNCTION: 0x00439D00
void FeslArray::FUN_00439D00(unsigned n)
{
    unsigned count = n;
    Elem *old = first;
    if (count > (unsigned)(end - old))
    {
        Elem *oldlast = last;
        Elem *p = count ? (Elem *)reinterpret_cast<AllocateCall>(FUN_0041CE80)(&allocator, count * sizeof(Elem), 0) : 0;
        FUN_00438A30(old, oldlast, p, (volatile unsigned &)n);
        reinterpret_cast<DestroyRangeCall>(FUN_00438ED0)(this, first, last);
        if (first)
            reinterpret_cast<DeallocateCall>(FUN_0041CEC0)(&allocator, first, (end - first) * sizeof(Elem));
        last = p + (last - first);
        end = p + count;
        first = p;
    }
}

// From src/ThirdParty_Fesl/0x00439E70_FUN_00439E70.cpp
// FUNCTION: 0x00439E70
Rec *Rec::operator=(const Rec &rhs)
{
    for (int i = 0; i < 32; i++)
        a[i] = rhs.a[i];
    for (int i = 0; i < 32; i++)
        b[i] = rhs.b[i];
    f44 = rhs.f44;
    f48 = rhs.f48;
    f4C = rhs.f4C;
    f50 = rhs.f50;
    f54 = rhs.f54;
    dt = rhs.dt;
    s.FUN_00438DF0(&rhs.s);
    return this;
}

// From src/ThirdParty_Fesl/0x0043A9E0_FUN_0043A9E0.cpp
// Inserts a copy of a buffer at pos, growing the vector if its storage is full.
// FUNCTION: 0x0043A9E0
template <> void eastl::vector<FeslBuffer>::FUN_0043A9E0(FeslIter position, const FeslBuffer &value)
{
    if (mpEnd != mpCapacity)
    {
        const FeslBuffer *pValue = &value;
        FeslBuffer *pPosition = position.base();
        if (pValue >= pPosition && pValue < mpEnd)
            ++pValue;
        ::new ((void *)mpEnd) FeslBuffer(*(mpEnd - 1));
        FUN_00438B20(pPosition, mpEnd - 1, mpEnd);
        if (pValue != pPosition)
            pPosition->FUN_0042A250(pValue->begin, pValue->current);
        ++mpEnd;
    }
    else
    {
        unsigned nPrevSize = unsigned(mpEnd - mpBegin);
        unsigned nNewSize = nPrevSize ? (2 * nPrevSize) : 1;
        FeslBuffer *pNewData =
            nNewSize ? static_cast<FeslBuffer *>(mAllocator.FUN_0041CE80(nNewSize * sizeof(FeslBuffer), 0)) : 0;
        FeslBuffer *pNewEnd = ucopy(FeslIter(mpBegin), position, FeslIter(pNewData)).base();
        ::new ((void *)pNewEnd) FeslBuffer(value);
        pNewEnd = ucopy(position, FeslIter(mpEnd), FeslIter(++pNewEnd)).base();
        FUN_00438650(mpBegin, mpEnd);
        if (mpBegin)
            mAllocator.FUN_0041CEC0(mpBegin, (mpCapacity - mpBegin) * sizeof(FeslBuffer));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}
