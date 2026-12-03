// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
class FeslTagOwner
{
  public:
    bool IsDwordSet_0x20();
    unsigned GetDword_0x20();
};
class FeslChunkFlag
{
    int data[3];

  public:
    FeslChunkFlag(Fesl::FeslUnknown_0041F960 *);
    bool FUN_00426790(void *);
};
struct FeslRecord
{
    int data[38];
};
FeslRecord *__fastcall FUN_004221B0(FeslRecord *);
struct Fesl4388Obj
{
    int data[24];
    Fesl4388Obj(const FeslRecord &);
};
struct Allocator
{
    void *FUN_0041CE80(unsigned, int);
};
struct Fesl4388Value
{
    Fesl4388Value(const Fesl4388Obj &);
};
struct Fesl4388Node
{
    Fesl4388Node *next;
    Fesl4388Node *prev;
    Fesl4388Value data;
};
struct FeslObject
{
    void FUN_00437B90(int, int);
};
typedef void (FeslObject::*Callback)(int, int);
struct FeslContainer
{
    void FUN_00437E20(Callback, int, int);
};
struct Service
{
    int FUN_00437650(int);
    char pad[0xa0];
    FeslContainer container;
};
struct Manager
{
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual Service *get();
};
extern Manager *DAT_00C1D9E4;
class FeslObjectImpl
{
    char pad[0x80];
    Fesl4388Node list;

  public:
    void FUN_00438C30(Fesl::FeslUnknown_0041F960 *, int);
};

#include <string.h>
namespace Physics
{
struct Fesl4388MemoryReadStream
{
    const char *vfunction8(const char *);
};
} // namespace Physics
struct Span
{
    char *first;
    char *last;
};
struct FeslEntry
{
    char *first;
    char *last;
    char pad[8];
    char *value;
    char pad14[12];
};
void __stdcall FUN_0041CEC0(void *, int);
bool FUN_00438210(const Span *, const FeslEntry *);
FeslEntry *FUN_004387F0(FeslEntry *, FeslEntry *, Span *, unsigned char);
struct FeslBuffer
{
    char *first;
    char *last;
    char *end;
    Physics::Fesl4388MemoryReadStream alloc;
    void FUN_00433270(const char *, const char *);
};
struct EntryRange
{
    FeslEntry *first;
    FeslEntry *second;
    __forceinline EntryRange(FeslEntry *a, FeslEntry *b) : first(a), second(b)
    {
    }
};
__forceinline FeslEntry *FindRange(FeslEntry *const &first, FeslEntry *end, Span *const &key, const unsigned char &flag)
{
    FeslEntry *it = FUN_004387F0(first, end, key, flag);
    EntryRange range(it, it);
    if (it != end && !FUN_00438210(key, it))
        range.second = it + 1;
    return range.first != range.second ? range.first : end;
}
struct FeslLookup
{
    int unk0;
    FeslEntry *first;
    FeslEntry *end;
    int unkC[2];
    unsigned char flag;
    bool FUN_00439950(const char *, char *, size_t);
};

#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Fesl/FeslDate.h"

extern int DAT_00AE56F8;

struct FeslPair32
{
    int data[8];
};

void __stdcall FUN_0041CEC0(void *p, int unused);
void __stdcall FUN_00438ED0(FeslPair32 *first, FeslPair32 *last);

struct FeslVecAlloc
{
    char c;
};

struct FeslPairVector
{
    FeslPair32 *first;
    FeslPair32 *last;
    FeslPair32 *end;
    FeslVecAlloc alloc;

    __forceinline ~FeslPairVector()
    {
        ((void(__thiscall *)(FeslPairVector *, FeslPair32 *, FeslPair32 *))FUN_00438ED0)(this, first, last);
        if (first)
        {
            int n = (end - first) * sizeof(FeslPair32);
            ((void(__thiscall *)(FeslVecAlloc *, void *, int))FUN_0041CEC0)(&alloc, first, n);
        }
    }
};

struct FeslDateTimeObj
{
    void *vftable;
    FeslPairVector vec;
    char pad14[0x68 - 0x14];
    Fesl::FeslDate date;

    void FUN_00439BC0();
};

// From src/ThirdParty_Fesl/0x00438C30_FUN_00438C30.cpp
// Reads records into the list and invokes the registered callback.
// FUNCTION: 0x00438C30
void FeslObjectImpl::FUN_00438C30(Fesl::FeslUnknown_0041F960 *owner, int unused)
{
    unsigned code;
    if (!owner->HasError())
    {
        FeslChunkFlag flag(owner);
        FeslRecord record;
        FUN_004221B0(&record);
        if (flag.FUN_00426790(&record))
        {
            do
            {
                Fesl4388Obj value(record);
                Fesl4388Node *head = &list;
                Allocator *allocator = (Allocator *)&head->data;
                Fesl4388Node *node = (Fesl4388Node *)allocator->FUN_0041CE80(0x68, 0);
                if (&node->data)
                    node->data.Fesl4388Value::Fesl4388Value(value);
                node->next = head;
                node->prev = head->prev;
                head->prev->next = node;
                head->prev = node;
            } while (flag.FUN_00426790(&record));
        }
        Service *service = DAT_00C1D9E4->get();
        code = service->FUN_00437650(0);
        Service *notify = DAT_00C1D9E4->get();
        notify->container.FUN_00437E20(&FeslObject::FUN_00437B90, (int)this, code);
    }
    else
    {
        unsigned v = owner->GetStatus();
        Service *service = DAT_00C1D9E4->get();
        code = service->FUN_00437650(v);
        Service *notify = DAT_00C1D9E4->get();
        notify->container.FUN_00437E20(&FeslObject::FUN_00437B90, (int)this, code);
    }
}

// From src/ThirdParty_Fesl/0x00439950_FUN_00439950.cpp
// Looks up a key and copies its associated string.
// FUNCTION: 0x00439950
bool FeslLookup::FUN_00439950(const char *key, char *output, size_t size)
{
    Physics::Fesl4388MemoryReadStream alloc;
    const char *name = alloc.vfunction8("EASTL basic_string");
    FeslBuffer str;
    str.first = 0;
    str.last = 0;
    str.end = 0;
    str.alloc.vfunction8(name);
    str.FUN_00433270(key, key + strlen(key));
    FeslEntry *result = FindRange(first, end, (Span *)&str, flag);
    if (result == end)
    {
        strncpy(output, "", size);
        if (str.end - str.first > 1 && str.first)
            ((void(__thiscall *)(Physics::Fesl4388MemoryReadStream *, void *, int))FUN_0041CEC0)(&str.alloc, str.first,
                                                                                                 str.end - str.first);
        return false;
    }
    if (!result->value)
        *output = 0;
    else
        strncpy(output, result->value, size);
    if (str.end - str.first > 1 && str.first)
        ((void(__thiscall *)(Physics::Fesl4388MemoryReadStream *, void *, int))FUN_0041CEC0)(&str.alloc, str.first,
                                                                                             str.end - str.first);
    return true;
}

// From src/ThirdParty_Fesl/0x00439BC0_FUN_00439BC0.cpp
// Destroys the embedded FeslDate and releases the vector storage.
// FUNCTION: 0x00439BC0
void FeslDateTimeObj::FUN_00439BC0()
{
    date.Fesl::FeslDate::~FeslDate();
    _ReadWriteBarrier();
    vftable = &DAT_00AE56F8;
    vec.~FeslPairVector();
}
