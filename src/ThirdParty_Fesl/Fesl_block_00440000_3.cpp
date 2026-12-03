// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#define FESL_OUT_OF_LINE_0041CC30
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "ServiceHubImpl.h"
#include <intrin.h>
#include <new>
#include "Stub.h"
#include <string.h>
#include "Physics/IPhysicsTriggerReport.h"
#include "Fesl/AccountService.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"

typedef void(__thiscall *FeslVirtualMethod)(void *, int, int, int, int);

template <> void eastl::ListBase<Fesl::FeslUnknown_00436F30, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslUnknown_00437050, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslUnknown_004371B0, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslDateTime, eastl::allocator>::DoClear();
template <> void eastl::ListBase<eastl::string, eastl::allocator>::DoClear();
template <>
void eastl::vector<eastl::pair<eastl::string, Fesl::FeslUnknown_0043C330>, eastl::allocator>::DoDestroyValues(
    value_type *first, value_type *last);

void __stdcall FUN_0041CEC0(void *, int);

#pragma intrinsic(_ReadWriteBarrier)
namespace Physics
{
struct Fesl4403MemoryReadStream
{
    int unk0;
    void vfunction8(const char *);
};
} // namespace Physics
extern int DAT_00AE5758;
struct FeslObject
{
    int unk[16];
    FeslObject(const FeslObject *);
};
struct Fesl4403Stream
{
    int *unk0;
    int pad4[14];
    int unk3C;
    int unk40[3];
    Physics::Fesl4403MemoryReadStream unk4C;
    unsigned char unk50;
    void FUN_0043FD80(const int *);
    Fesl4403Stream *FUN_00440760(const Fesl4403Stream &);
};
__forceinline void init(int *v)
{

    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    ((Physics::Fesl4403MemoryReadStream *)(v + 3))->vfunction8("EASTL vector");
    ((Stub *)(v + 3))->NoOp_4("EASTL vector_map");
}
__forceinline void copy(int *dst, const int *src)
{
    ((Fesl4403Stream *)dst)->FUN_0043FD80(src);
    unsigned char flag = *((const unsigned char *)src + 16);
    _ReadWriteBarrier();
    *((unsigned char *)dst + 16) = flag;
}
// Copies the base and the embedded vector map.

struct FeslStorage
{
    char *begin;
    char *end;
    FeslStorage *FUN_0042A250(char *, char *);
};
struct Fesl4403Owner
{
    char pad[0x3c];
    Fesl4403Owner *FUN_0043C190(const int *);
};
struct Tail
{
    char pad[0x10];
    void FUN_0043FD80(const int *);
};

// Inserts a value into an ordered tree if it is absent.

// Copies a string into the object and stores two values.

// Searches the linked items for a matching nonzero key.

void __cdecl operator delete(void *) throw();

namespace Physics
{
}

struct Copy36
{
    int values[9];
};
#pragma pack(push, 1)
typedef struct
{
    int unk0;
    char unk4[128];
    int unk84;
    int unk88, unk8C, unk90, unk94, unk98;
    char unk9C[12];
    unsigned char unkA8;
    char padA9[7];
    int unkB0, unkB4;
    char unkB8;
    Copy36 unkB9;
    unsigned char unkDD;
    void *FUN_00442970(const void *source);
} Data;
#pragma pack(pop)
// Copies the populated fields of an object.

extern void *__fastcall FUN_00420DC0(int *, void *, unsigned);
extern int DAT_00AE59C0;
extern int DAT_00AE59B0;
// Allocates a block of nodes and links them into a free list.

// Forwards three arguments to virtual slot 0x34 with a zero third argument.

struct FeslValue
{
    int unk0, unk4;
    __int64 unk8, unk10;
};
struct FeslOwnerLink;
struct FeslInsertResult
{
    FeslOwnerLink *node;
    bool inserted;
};
struct FeslTree
{
    int unk0;
    FeslOwnerLink *head;
    FeslOwnerLink **FUN_00442250(FeslOwnerLink **, FeslValue *);
};
struct FeslBufferOwner
{
    virtual void f0();
    virtual FeslBufferOwner *f1();
    int pad[0x37];
    FeslTree tree;
};
struct FeslOwnerLink
{
    virtual void f0();
    virtual FeslBufferOwner *f1();
    FeslOwnerLink *next;
};
struct OwnerSet
{
    void FUN_00442F90(FeslInsertResult *out, FeslBufferOwner **key, int unused);
};
struct FeslOwnerList
{
    int pad[6];
    FeslOwnerLink *head;
    void FUN_004435B0(FeslValue *value, OwnerSet *set);
};

ServiceHubImpl *FUN_0041E250();
struct Fesl4403Pair
{
    int a, b;
};

// From src/ThirdParty_Fesl/0x00440450_FUN_00440450.cpp
// FUNCTION: 0x00440450
Fesl::AchievementManagerImpl::~AchievementManagerImpl()
{
    DAT_00C1D9E4->RemoveListener(static_cast<FeslUnknown_0041D440 *>(this));
    DAT_00C1DA20->FUN_00433310(static_cast<FeslUnknown_0041CC70 *>(this));
    lastStatus = 0;
    unk3C = 0;
    unk40 = 0;
}

// From src/ThirdParty_Fesl/0x00440760_FUN_00440760.cpp
// FUNCTION: 0x00440760
Fesl4403Stream *Fesl4403Stream::FUN_00440760(const Fesl4403Stream &other)
{
    ((FeslObject *)this)->FeslObject::FeslObject((const FeslObject *)&other);
    unk0 = &DAT_00AE5758;
    init(unk40);
    unk3C = other.unk3C;
    copy(unk40, other.unk40);
    return this;
}

// From src/ThirdParty_Fesl/0x00440AD0_FUN_00440AD0.cpp
// FUNCTION: 0x00440AD0
int *FUN_00440AD0(int *a, int *b, int *c)
{
    if (b != a)
    {
        int *q = c + 0x13;
        int *p = b + 0x13;
        do
        {
            b = b + -0x19;
            c = c + -0x19;
            p = p + -0x19;
            q = q + -0x19;
            if (b != c)
                ((FeslStorage *)c)->FUN_0042A250((char *)*b, (char *)p[-0x12]);
            ((Fesl4403Owner *)(q - 0xf))->FUN_0043C190(p - 0xf);
            q[0] = p[0];
            ((Tail *)(q + 1))->FUN_0043FD80(p + 1);
            *((char *)q + 0x14) = *((char *)p + 0x14);
        } while (b != a);
    }
    return c;
}

// From src/ThirdParty_Fesl/0x00442970_FUN_00442970.cpp
// FUNCTION: 0x00442970
void *Data::FUN_00442970(const void *source)
{
    Data *dst = this;
    const Data *src = (const Data *)source;
    for (int i = 0; i < 128; ++i)
        dst->unk4[i] = src->unk4[i];
    dst->unk88 = src->unk88;
    dst->unk8C = src->unk8C;
    dst->unk90 = src->unk90;
    dst->unk94 = src->unk94;
    dst->unk98 = src->unk98;
    for (int j = 0; j < 12; ++j)
        dst->unk9C[j] = src->unk9C[j];
    dst->unkA8 = src->unkA8;
    dst->unkB0 = src->unkB0;
    dst->unkB4 = src->unkB4;
    dst->unkB8 = src->unkB8;

    dst->unkB9 = src->unkB9;
    dst->unkDD = src->unkDD;
    return dst;
}

// From src/ThirdParty_Fesl/0x004435B0_FUN_004435B0.cpp
// Adds every listed owner whose tree holds the value to the given set.
// FUNCTION: 0x004435B0
void FeslOwnerList::FUN_004435B0(FeslValue *value, OwnerSet *set)
{
    if (!value)
        return;
    FeslOwnerLink *first = head;
    if (first)
    {
        FeslOwnerLink *node = first;
        do
        {
            FeslBufferOwner *entry = 0;
            if (node)
            {
                entry = node->f1();
                node = node->next;
            }
            FeslOwnerLink *it;
            FeslTree *tree = &entry->tree;
            tree->FUN_00442250(&it, value);
            if (it != (FeslOwnerLink *)&tree->head)
            {
                unsigned flag;
                *(bool *)&flag = false;
                FeslInsertResult result;
                FeslBufferOwner *e = entry;
                set->FUN_00442F90(&result, &e, flag);
            }
        } while (node);
    }
}

// From src/ThirdParty_Fesl/0x00443E60_FUN_00443E60.cpp
// Builds a request from one or two arrays and submits it.
// FUNCTION: 0x00443E60
void Fesl::UserManagerImpl::vf3C(int aArg, int countArg, int bArg, int valuesArg)
{
    const char **a = reinterpret_cast<const char **>(aArg);
    unsigned count = static_cast<unsigned>(countArg);
    int *b = reinterpret_cast<int *>(bArg);
    const int *values = reinterpret_cast<const int *>(valuesArg);
    int fieldsStorage[sizeof(TxnPacket) / sizeof(int)];
    TxnPacket *fields = reinterpret_cast<TxnPacket *>(fieldsStorage);
    unsigned char *mem;
    if (!b)
    {
        unsigned size = count * 0x50 + 0x100;
        mem = (unsigned char *)Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2);
        new (fields) TxnPacket(mem, size);
        static_cast<AccountService *>(FUN_0041E250()->GetService0())->vf28(fields, 0, 0, a, count, 0, 0);
        FUN_00443B80(fields, values);
    }
    else
    {
        unsigned size = count * 0x70 + 0x100;
        mem = (unsigned char *)Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2);
        new (fields) TxnPacket(mem, size);
        Fesl4403Pair *pairs = (Fesl4403Pair *)Fesl::Allocator::GetInstance()->vf07_Allocate(count * 8, 2);
        for (unsigned i = 0; i < count; i++)
        {
            pairs[i].a = b[i];
            pairs[i].b = reinterpret_cast<int>(a[i]);
        }
        static_cast<AccountService *>(FUN_0041E250()->GetService0())
            ->vf24(fields, 0, 0, reinterpret_cast<const char **>(pairs), count);
        FUN_00443B80(fields, values);
        Fesl::Allocator::GetInstance()->vf08_Free(pairs, 2);
    }
    Fesl::Allocator::GetInstance()->vf08_Free(mem, 2);
    fields->~TxnPacket();
}
