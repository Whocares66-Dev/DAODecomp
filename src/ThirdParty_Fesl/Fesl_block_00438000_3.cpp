#include <new>
#include "Fesl/FeslDateTime.h"
#include "Physics/JointPrototype.h"

typedef void (*Callback)();
extern void *DAT_00BF1E10;
extern void FUN_00437BD0();
extern void FUN_00437500();
struct Iter
{
    int *p;
    __forceinline Iter(int *x) : p(x)
    {
    }
    __forceinline Iter(const Iter &x) : p(x.p)
    {
    }
};
struct Val
{
    int p;
    __forceinline Val(int x) : p(x)
    {
    }
    __forceinline Val(const Val &x) : p(x.p)
    {
    }
};
extern void __cdecl FUN_00437F20(Val, Iter, Callback);
class FUN_004383E0_this
{
  public:
    int pad;
    int value;
    void FUN_004383E0(void *param);
};
// Initializes a helper while temporarily setting a callback.

struct FeslDateTimeNode;
class FeslDateTimeData
{
  public:
    void FUN_0041cec0(void *, int);
};
// A list of Fesl::FeslDateTime nodes; this is the list header (sentinel node).
class FeslDateTimeList
{
  public:
    FeslDateTimeNode *next;
    int pad4;
    FeslDateTimeData data;
    ~FeslDateTimeList();
};
struct FeslDateTimeNode
{
    FeslDateTimeNode *next;
    FeslDateTimeNode *prev;
    Fesl::FeslDateTime value;
};
// Removes each linked node and releases its storage.

struct Node;
struct FeslAllocator
{
    void *FUN_0041CE80(unsigned, int);
};
struct FeslRecord
{
    char data[0x60];
    FeslRecord(const FeslRecord &other);
};
struct Node
{
    Node *next;
    Node *prev;
    FeslRecord value;
};
// A list of FeslRecord nodes; this is the list header (sentinel node).
class FeslRecordList
{
  public:
    void FUN_00438560(Node *, Node *, Node *, int);
};
// Copies a range of linked records before the given position.

extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
#pragma function(memcmp)
struct FeslEntry
{
    char *first;
    char *last;
    int unk08[6];
};
struct FeslKey
{
    char *first;
    char *last;
};
// Finds the lower bound of a byte-string key in a sorted range.

namespace Physics
{
class MemoryReadStream
{
  public:
    void vfunction8(const MemoryReadStream &);
};
} // namespace Physics
class FeslBuffer
{
  public:
    const char *unk0;
    const char *unk4;
    const char *unk8;
    Physics::MemoryReadStream unkC;
    void FUN_00433270(const char *, const char *);
};
struct Pair
{
    FeslBuffer a, b;
};
// Copies pairs of buffers into an output range.

struct Buffer
{
    void FUN_0041CEC0(void *p, int size);
};

struct FeslNode
{
    FeslNode *next;
    int unk04;
    void *cursor;
    int unk0C;
    void *end;
    Buffer allocator;
};

struct FeslList
{
    FeslNode *next;
    int unk04;
    Buffer allocator;
    void Clear();
};

struct Obj
{
    int pad[16];
};
struct Entry
{
    bool FUN_00439950(int, int, int);
};
struct Container
{
    int pad[16];
    int *begin;
    int *end;
    bool FUN_00439A80(int key, int a, int b, int c);
};
// Checks each entry for the key and forwards the matching entry's fields.

struct FeslElem32
{
    int data[8];
};

struct FeslVecAlloc
{
    int unk0;
    void FUN_0041CEC0(void *p, int bytes);
};

struct FeslVec32
{
    FeslElem32 *first;
    FeslElem32 *last;
    FeslElem32 *end;
    FeslVecAlloc alloc;
    void FUN_00438ED0(FeslElem32 *a, FeslElem32 *b);
    __forceinline ~FeslVec32() throw()
    {
        FUN_00438ED0(first, last);
        if (first)
            alloc.FUN_0041CEC0(first, (end - first) * 32);
    }
};

// Scalar deleting destructor of a Fesl class (vftable 0x00AE56F8) owning a
// 32-byte-element vector at +4.
class FeslUnknown_0043A4C0
{
  public:
    FeslUnknown_0043A4C0();
    virtual ~FeslUnknown_0043A4C0() throw()
    {
    }
    FeslVec32 unk04;
};

FeslUnknown_0043A4C0::FeslUnknown_0043A4C0()
{
}

struct FUN_0043AEA0_Class
{
    int unk00[17];
    int unk44;
    void FUN_0043A0D0();
    int FUN_0043AEA0();
};

// Stand-in: the owning class is unnamed in the packet; callee 0x0043A0D0 is a
// member taking no stack arguments.
struct FeslObj
{
    char pad0[0x44];
    int unk44;
    void FUN_0043A0D0();
    bool FUN_0043AEB0();
};

struct FUN_00438690_Obj
{
    int data[8];
    FUN_00438690_Obj *FUN_00438690(int *param);
};

struct FUN_0043B260_Obj
{
    FUN_00438690_Obj *begin;
    FUN_00438690_Obj *end;
    FUN_00438690_Obj *capacity;
    void FUN_0043ac60(FUN_00438690_Obj *pos, int *param);
    FUN_00438690_Obj *FUN_0043B260(FUN_00438690_Obj *pos, int *param);
};

struct Value
{
    virtual void f0();
    virtual int count();
    virtual void *find(const char *);
};
struct Stamp
{
    __int64 time;
    int flag;
};
struct Result
{
    void FUN_00436EC0(Stamp *);
};
struct Clock2
{
    virtual void f0();
    virtual void f1();
    virtual __int64 f2();
};
struct Clock1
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
    virtual Clock2 *f10();
};
struct Root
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
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual Clock1 *f18();
};
extern Root *DAT_00C1D9E4;
bool FUN_00436E80();
struct FeslObject
{
    char pad[0x50];
    Value value;
    void FUN_0043B390();
    Result *FUN_0043B620(const char *);
};

// From src/ThirdParty_Fesl/0x004383E0_FUN_004383E0.cpp
// FUNCTION: 0x004383E0
void FUN_004383E0_this::FUN_004383E0(void *param)
{
    if (param)
        DAT_00BF1E10 = param;
    FUN_00437F20(Val(value), Iter(&value), FUN_00437BD0);
    DAT_00BF1E10 = (void *)FUN_00437500;
}

// From src/ThirdParty_Fesl/0x00438530_FUN_00438530.cpp
// FUNCTION: 0x00438530
FeslDateTimeList::~FeslDateTimeList()
{
    FeslDateTimeNode *node = next;
    if (node != (FeslDateTimeNode *)this)
    {
        do
        {
            FeslDateTimeNode *old = node;
            node = node->next;
            old->value.Fesl::FeslDateTime::~FeslDateTime();
            data.FUN_0041cec0(old, 0x14);
        } while (node != (FeslDateTimeNode *)this);
    }
}

// From src/ThirdParty_Fesl/0x00438560_FUN_00438560.cpp
// FUNCTION: 0x00438560
void FeslRecordList::FUN_00438560(Node *pos, Node *first, Node *last, int unused)
{
    for (; first != last; first = first->next)
    {
        Node *node = (Node *)((FeslAllocator *)((char *)this + 8))->FUN_0041CE80(0x68, 0);
        if (&node->value)
            node->value.FeslRecord::FeslRecord(first->value);
        node->next = pos;
        node->prev = pos->prev;
        pos->prev->next = node;
        pos->prev = node;
    }
}

// From src/ThirdParty_Fesl/0x004387F0_FUN_004387F0.cpp
// FUNCTION: 0x004387F0
FeslEntry *FUN_004387F0(FeslEntry *first, FeslEntry *last, const FeslKey *key)
{
    int count = last - first;
    if (count > 0)
    {
        char *b = key->first;
        int blen = key->last - b;
        do
        {
            int half = count >> 1;
            FeslEntry *middle = first + half;
            char *a = middle->first;
            int alen = middle->last - a;
            const int &n = blen < alen ? blen : alen;
            int cmp = memcmp(a, b, n);
            if (cmp == 0)
            {
                if (alen < blen)
                    cmp = -1;
                else
                    cmp = alen > blen;
            }
            if (cmp < 0)
            {
                first = middle + 1;
                count -= half + 1;
            }
            else
                count = half;
        } while (count > 0);
    }
    return first;
}

// From src/ThirdParty_Fesl/0x00438A30_FUN_00438A30.cpp
// FUNCTION: 0x00438A30
Pair **FUN_00438A30(Pair **out, Pair *first, Pair *last, Pair *dest)
{
    *out = dest;
    if (first != last)
    {
        const char **src = &first->b.unk4;
        while (first != last)
        {
            Pair *p = *out;
            if (p)
            {
                p->a.unk0 = 0;
                p->a.unk4 = 0;
                p->a.unk8 = 0;
                p->a.unkC.vfunction8(*(Physics::MemoryReadStream *)(src - 2));
                p->a.FUN_00433270(first->a.unk0, src[-4]);
                FeslBuffer *q = &p->b;
                q->unk0 = 0;
                q->unk4 = 0;
                q->unk8 = 0;
                q->unkC.vfunction8(*(Physics::MemoryReadStream *)(src + 2));
                q->FUN_00433270(src[-1], src[0]);
            }
            ++*out;
            ++first;
            src += 8;
        }
    }
    return out;
}

// From src/ThirdParty_Fesl/0x00438F30_FUN_00438F30.cpp
// FUNCTION: 0x00438F30
void FeslList::Clear()
{
    FeslNode *following = next;
    while (following != (FeslNode *)this)
    {
        FeslNode *node = following;
        following = node->next;
        void *cursor = node->cursor;
        int count = (char *)node->end - (char *)cursor;
        if (count > 1 && cursor != 0)
            node->allocator.FUN_0041CEC0(cursor, count);
        allocator.FUN_0041CEC0(node, 0x18);
    }
}

// From src/ThirdParty_Fesl/0x00439930_FUN_00439930.cpp
// FUNCTION: 0x00439930
Physics::JointPrototype *Physics::JointPrototype::ScalarDeletingDtor(unsigned flags)
{
    this->JointPrototype::~JointPrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_Fesl/0x00439A80_FUN_00439A80.cpp
// FUNCTION: 0x00439A80
bool Container::FUN_00439A80(int key, int a, int b, int c)
{
    register int wanted = key;
    int *p = begin;
    int *e = end;
    while (p != e)
    {
        Entry *data = (Entry *)((char *)p + 0x10);
        if (p[28] == wanted)
            return data->FUN_00439950(a, b, c);
        p = (int *)((char *)p + 0x88);
    }
    return false;
}

// From src/ThirdParty_Fesl/0x0043A4C0_FUN_0043A4C0.cpp
// FUNCTION: 0x0043A4C0 FeslUnknown_0043A4C0::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x0043AEA0_FUN_0043AEA0.cpp
// FUNCTION: 0x0043AEA0
int FUN_0043AEA0_Class::FUN_0043AEA0()
{
    FUN_0043A0D0();
    return unk44;
}

// From src/ThirdParty_Fesl/0x0043AEB0_FUN_0043AEB0.cpp
// FUNCTION: 0x0043AEB0
bool FeslObj::FUN_0043AEB0()
{
    FUN_0043A0D0();
    return 0 < unk44;
}

// From src/ThirdParty_Fesl/0x0043B260_FUN_0043B260.cpp
// FUNCTION: 0x0043B260
FUN_00438690_Obj *FUN_0043B260_Obj::FUN_0043B260(FUN_00438690_Obj *pos, int *param)
{
    int index = ((int)pos - (int)begin) >> 5;
    if (end == capacity || pos != end)
    {
        FUN_0043ac60(pos, param);
    }
    else
    {
        FUN_00438690_Obj *oldEnd = end;
        end = (FUN_00438690_Obj *)((char *)oldEnd + 0x20);
        if (oldEnd != 0)
            oldEnd->FUN_00438690(param);
    }
    return (FUN_00438690_Obj *)((char *)begin + index * 0x20);
}

// From src/ThirdParty_Fesl/0x0043B620_FUN_0043B620.cpp
// Finds an entry and records its timestamp when enabled.
// FUNCTION: 0x0043B620
Result *FeslObject::FUN_0043B620(const char *name)
{
    if (!name || !*name)
        return 0;
    if (value.count() <= 0)
    {
        FUN_0043B390();
        return (Result *)value.find(name);
    }
    Result *result = (Result *)value.find(name);
    if (!result)
    {
        FUN_0043B390();
        result = (Result *)value.find(name);
    }
    if (FUN_00436E80())
    {
        Stamp stamp;
        stamp.time = DAT_00C1D9E4->f18()->f10()->f2();
        stamp.flag = 1;
        result->FUN_00436EC0(&stamp);
    }
    return result;
}
