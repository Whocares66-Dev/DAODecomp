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
#include "Fesl/AccountService.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"

template <> void eastl::ListBase<Fesl::FeslUnknown_00436F30, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::AchievementGroup, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslUnknown_004371B0, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::FeslDateTime, eastl::allocator>::DoClear();
template <> void eastl::ListBase<eastl::string, eastl::allocator>::DoClear();
template <>
void eastl::vector<eastl::pair<eastl::string, Fesl::AchievementGroupEntry>, eastl::allocator>::DoDestroyValues(
    value_type *first, value_type *last);
template <>
eastl::vector<eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry>, eastl::allocator> &eastl::
    vector<eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry>, eastl::allocator>::operator=(
        const eastl::vector<eastl::pair<eastl::string, Fesl::AchievementDefinitionEntry>, eastl::allocator> &x);
template <> eastl::string &eastl::string::assign(const char *pBegin, const char *pEnd);

typedef Fesl::GroupMap::value_type GroupEntry;

#pragma intrinsic(_ReadWriteBarrier)

struct Copy36
{
    int values[9];
};
#pragma pack(push, 1)
struct UserRecordCopy
{
    int vtable;
    char name[128];
    int reserved84;
    int idLo, idHi, value90, value94, value98;
    char extra9C[12];
    unsigned char flagA8;
    char padA9[7];
    int masterIdLo, masterIdHi;
    char flagB8;
    Copy36 payload;
    unsigned char active;
    void *FUN_00442970(const void *source);
};
#pragma pack(pop)

struct FeslValue
{
    int a, b;
    __int64 c, d;
};
struct FeslOwnerLink;
struct FeslInsertResult
{
    FeslOwnerLink *node;
    bool inserted;
};
struct FeslTree
{
    int pad0;
    FeslOwnerLink *head;
    FeslOwnerLink **Find(FeslOwnerLink **, FeslValue *);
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
struct KeyTreeNode;
struct KeyInsertResult
{
    KeyTreeNode *node;
    bool inserted;
};
struct KeyTree
{
    void Insert(KeyInsertResult *out, unsigned *key, int unused);
};
struct FeslOwnerList
{
    int pad[6];
    FeslOwnerLink *head;
    void FUN_004435B0(FeslValue *value, KeyTree *set);
};

ServiceHubImpl *FUN_0041E250();
struct UserNamePair
{
    int a, b;
};

// From src/ThirdParty_Fesl/0x00440450_FUN_00440450.cpp
// FUNCTION: 0x00440450
Fesl::AchievementManagerImpl::~AchievementManagerImpl()
{
    DAT_00C1D9E4->RemoveListener(this);
    DAT_00C1DA20->RemoveStateListener(this);
    lastStatus = 0;
    unk3C = 0;
    unk40 = 0;
}

// From src/ThirdParty_Fesl/0x00440760_FUN_00440760.cpp
// Copies the base and the embedded vector map.
// FUNCTION: 0x00440760
Fesl::AchievementGroupEntry::AchievementGroupEntry(const AchievementGroupEntry &other) : AttributedRecord(other)
{
    indexed = other.indexed;
    entries = other.entries;
}

// From src/ThirdParty_Fesl/0x00440AD0_FUN_00440AD0.cpp
// FUNCTION: 0x00440AD0 eastl::copy_backward_impl<0,std::random_access_iterator_tag>::do_copy<eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *,eastl::pair<eastl::basic_string<char,eastl::allocator>,Fesl::AchievementGroupEntry> *>
template GroupEntry *eastl::copy_backward_impl<false, std::random_access_iterator_tag>::do_copy<
    GroupEntry *, GroupEntry *>(GroupEntry *, GroupEntry *, GroupEntry *);

// From src/ThirdParty_Fesl/0x00442970_FUN_00442970.cpp
// Copies the populated fields of an object.
// FUNCTION: 0x00442970
void *UserRecordCopy::FUN_00442970(const void *source)
{
    UserRecordCopy *dst = this;
    const UserRecordCopy *src = (const UserRecordCopy *)source;
    for (int i = 0; i < 128; ++i)
        dst->name[i] = src->name[i];
    dst->idLo = src->idLo;
    dst->idHi = src->idHi;
    dst->value90 = src->value90;
    dst->value94 = src->value94;
    dst->value98 = src->value98;
    for (int j = 0; j < 12; ++j)
        dst->extra9C[j] = src->extra9C[j];
    dst->flagA8 = src->flagA8;
    dst->masterIdLo = src->masterIdLo;
    dst->masterIdHi = src->masterIdHi;
    dst->flagB8 = src->flagB8;

    dst->payload = src->payload;
    dst->active = src->active;
    return dst;
}

// From src/ThirdParty_Fesl/0x004435B0_FUN_004435B0.cpp
// Adds every listed owner whose tree holds the value to the given set.
// FUNCTION: 0x004435B0
void FeslOwnerList::FUN_004435B0(FeslValue *value, KeyTree *set)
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
            tree->Find(&it, value);
            if (it != (FeslOwnerLink *)&tree->head)
            {
                unsigned flag;
                *(bool *)&flag = false;
                KeyInsertResult result;
                unsigned e = reinterpret_cast<unsigned>(entry);
                set->Insert(&result, &e, flag);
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
        UserNamePair *pairs = (UserNamePair *)Fesl::Allocator::GetInstance()->vf07_Allocate(count * 8, 2);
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
