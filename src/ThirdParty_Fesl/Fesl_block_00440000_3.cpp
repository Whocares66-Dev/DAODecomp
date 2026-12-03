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
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_00443450.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"

template <> void eastl::ListBase<Fesl::AchievementGrant, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::AchievementGroup, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::AchievementAward, eastl::allocator>::DoClear();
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
Fesl::UserInfoImpl &Fesl::UserInfoImpl::operator=(const UserInfoImpl &source)
{
    for (int i = 0; i < 128; ++i)
        name[i] = source.name[i];
    userId = source.userId;
    sessionIdLow = source.sessionIdLow;
    sessionIdHigh = source.sessionIdHigh;
    sequenceId = source.sequenceId;
    for (int j = 0; j < 12; ++j)
        flags[j] = source.flags[j];
    flags[12] = source.flags[12];
    externalId = source.externalId;
    hasExternalId = source.hasExternalId;
    *reinterpret_cast<Copy36 *>(data) = *reinterpret_cast<const Copy36 *>(source.data);
    active = source.active;
    return *this;
}

// From src/ThirdParty_Fesl/0x004435B0_FUN_004435B0.cpp
// Adds every listed owner whose tree holds the value to the given set.
// FUNCTION: 0x004435B0
void Fesl::UserManagerImpl::FUN_004435B0(UserKey *value, void *setArg)
{
    if (!value)
        return;
    PoolNode *first = entries.head;
    if (first)
    {
        PoolNode *node = first;
        do
        {
            UserRecordEntry *entry = 0;
            if (node)
            {
                entry = static_cast<UserRecordEntry *>(node->GetValue());
                node = node->next;
            }
            UserKeySet *tree = &entry->keys;
            UserKeySet::Iterator it = tree->Find(*value);
            if (it.node != tree->EndNode())
            {
                unsigned flag;
                *(bool *)&flag = false;
                KeyInsertResult result;
                unsigned e = reinterpret_cast<unsigned>(entry);
                static_cast<KeyTree *>(setArg)->Insert(&result, &e, flag);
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
