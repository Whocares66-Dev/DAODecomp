// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#define FESL_OUT_OF_LINE_0041CC30
#include "ServiceHubImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/FeslUnknown_004422B0.h"
#include "Fesl/FeslUnknown_00442DD0.h"
#include <intrin.h>
#include <string.h>
#include <new>

template <> void eastl::ListBase<Fesl::AchievementGroup, eastl::allocator>::DoClear();
template <> void eastl::string::RangeInitialize(const char *pBegin, const char *pEnd);
template <> eastl::string &eastl::string::assign(const char *pBegin, const char *pEnd);

typedef Fesl::GroupMap::base_type GroupVector;
typedef GroupVector::value_type GroupPair;
typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::base_type EntryVector;
template <> EntryVector &EntryVector::operator=(const EntryVector &);

struct GroupPairCopy : GroupPair
{
    GroupPairCopy(const GroupPairCopy &other);
    GroupPairCopy &operator=(const GroupPairCopy &other);
};

__forceinline void backward(void **first, void **last, void **dest)
{
    int bytes = reinterpret_cast<char *>(last) - reinterpret_cast<char *>(first);
    memmove(dest - (last - first), first, bytes);
}

// From src/ThirdParty_Fesl/0x00440070_FUN_00440070.cpp
// Initializes the object, its lists, buffer, and registrations.
// FUNCTION: 0x00440070
Fesl::AchievementManagerImpl::AchievementManagerImpl(ServiceHubImpl *hub)
{
    unk3C = hub;
    lastStatus = 0;
    unk40 = 0;
    unk44 = 0;
    error = 0;
    state = 1;
    DAT_00C1DA20->AddStateListener(this);
    DAT_00C1D9E4->AddIdleListener(this);
}

// From src/ThirdParty_Fesl/0x00440240_FUN_00440240.cpp
// FUNCTION: 0x00440240
void Fesl::AchievementManagerImpl::RemoveListener(AchievementManagerListener *listener)
{
    void **p = callbacks.entries.first;
    void **end = callbacks.entries.last;
    if (p == end)
        return;
    do
    {
        if (*p == listener)
        {
            *p = 0;
            return;
        }
        ++p;
    } while (p != end);
}

// FUNCTION: 0x00440400
void Fesl::AchievementManagerImpl::AddListener(AchievementManagerListener *listener)
{
    callbacks.Add(listener);
}

// From src/ThirdParty_Fesl/0x00440270_FUN_00440270.cpp
// FUNCTION: 0x00440270
void Fesl::AchievementManagerImpl::PrimarySlot10()
{
    FUN_00437C20(0);
}

// From src/ThirdParty_Fesl/0x00440280_FUN_00440280.cpp
// Inserts an element into a growable array.
// FUNCTION: 0x00440280
void Fesl::InlinePtrVector::Insert(void **pos, void *const &value)
{
    void **curLast = last;
    if (curLast != limit)
    {
        void *const *source = &value;
        if (&value >= pos && &value < curLast)
            source = &value + 1;
        if (curLast)
            *curLast = curLast[-1];
        backward(pos, last - 1, last);
        *pos = *source;
        ++last;
    }
    else
    {
        int count = curLast - first;
        int capacity;
        if (count != 0)
            capacity = count + count;
        else
            capacity = 1;
        void **dst = capacity ? static_cast<void **>(
                                    reinterpret_cast<Fesl::ContainerAllocator *>(&allocator)->Allocate(capacity * 4, 0))
                              : 0;
        int n = reinterpret_cast<char *>(pos) - reinterpret_cast<char *>(first);
        void **p = reinterpret_cast<void **>(memmove(dst, first, n)) + (n >> 2);
        if (p)
            *p = value;
        n = reinterpret_cast<char *>(last) - reinterpret_cast<char *>(pos);
        void **finish = reinterpret_cast<void **>(memmove(p + 1, pos, n)) + (n >> 2);
        if (first)
            allocator.Release(first, limit);
        first = dst;
        last = finish;
        limit = dst + capacity;
    }
}

// From src/ThirdParty_Fesl/0x00440410_FUN_00440410.cpp
// FUNCTION: 0x00440410
void Fesl::AchievementManagerImpl::PrimarySlot44()
{
    ownedGrants.values.clear();
}

// From src/ThirdParty_Fesl/0x004405D0_FUN_004405D0.cpp
// FUNCTION: 0x004405D0
Fesl::AchievementManagerImpl *FUN_004405D0(ServiceHubImpl *hub)
{
    void *p = FUN_0041E210(sizeof(Fesl::AchievementManagerImpl));
    if (p != 0)
        return new (p) Fesl::AchievementManagerImpl(hub);
    return 0;
}

// From src/ThirdParty_Fesl/0x00440880_FUN_00440880.cpp
// FUNCTION: 0x00440040 Fesl::AchievementGroupList::`scalar deleting destructor'
// FUNCTION: 0x00440880 Fesl::AchievementManagerImpl::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x00440910_FUN_00440910.cpp
// FUNCTION: 0x00440910
GroupPairCopy::GroupPairCopy(const GroupPairCopy &other) : GroupPair(other.first, other.second)
{
}

// From src/ThirdParty_Fesl/0x00440950_FUN_00440950.cpp
// Assignment: copies storage, owner data, and trailing fields from another record.
// FUNCTION: 0x00440950
GroupPairCopy &GroupPairCopy::operator=(const GroupPairCopy &other)
{
    first = other.first;
    second = other.second;
    return *this;
}

// From src/ThirdParty_Fesl/0x004422B0_FUN_004422B0.cpp
// Iteratively walks child links and releases each node.
// FUNCTION: 0x004422B0
void Fesl::TempIdSet::FUN_004422B0(FeslTreeNode *node)
{
    while (node != 0)
    {
        FUN_004422B0(node->mpNodeRight);
        FeslTreeNode *next = node->mpNodeLeft;
        allocator.Free(node, 0x14);
        node = next;
    }
}

// From src/ThirdParty_Fesl/0x00442370_FUN_00442370.cpp
// Allocates and inserts a new red-black tree node at position, returning an iterator to it.
// FUNCTION: 0x00442370
Fesl::UserKeySet::Iterator Fesl::UserKeySet::FUN_00442370(FeslTreeNode *parent, const UserKey &key, bool forceRight)
{
    int insertLeft = (!forceRight && parent != &sentinel && !(key < static_cast<Node *>(parent)->value)) ? 1 : 0;
    Node *node = static_cast<Node *>(allocator.Allocate(sizeof(Node), 0));
    new (&node->value) UserKey(key);
    FUN_00421200(node, parent, &sentinel, insertLeft);
    ++count;
    return Iterator(node);
}
