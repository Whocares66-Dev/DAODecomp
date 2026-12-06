// The original translation unit of the object 0x00442230..0x00443FC0 (Fesl user manager), functions in exe order
// (dev/translation-units.md section 6: one of the library's own objects, after the achievement object).

// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_004425C0.h"
#include "Fesl/FeslUnknown_00442930.h"
#include "Fesl/FeslUnknown_00443A90.h"
#include <new>
#pragma inline_depth(0)
#include "Fesl/FeslUnknown_004424B0.h"
#pragma inline_depth()
#include "Fesl/UserManagerImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/FeslUnknown_004422B0.h"
#include "Fesl/FeslUnknown_00442940.h"
#include "Fesl/FeslUnknown_00442B40.h"
#include "Fesl/FeslUnknown_00442DD0.h"
#include "Fesl/FeslUnknown_00443450.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserInfoListReader.h"
#include "Fesl/UserInfoRecord.h"
#include "Fesl/UserManagerListener.h"
#include <intrin.h>
#include <string.h>
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "ServiceHubImpl.h"
#include "Fesl/AccountService.h"
#include "Fesl/AchievementService.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>
#include <EASTL/string.h>
#include <EASTL/vector_map.h>

void *FUN_0041E210(unsigned size);

static __forceinline FeslTreeNode *MinNode(FeslTreeNode *p)
{
    while (p->mpNodeRight)
        p = p->mpNodeRight;
    return p;
}

static __forceinline FeslTreeNode *MaxNode(FeslTreeNode *p)
{
    while (p->mpNodeLeft)
        p = p->mpNodeLeft;
    return p;
}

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

struct KeyTreeNode : FeslTreeNode
{
    unsigned key;
};

struct KeyInsertResult
{
    KeyTreeNode *node;
    bool inserted;
};

struct KeyTree
{
    int pad0;
    FeslTreeNode sentinel;
    int count;
    Fesl::ContainerAllocator allocator;
    void Insert(KeyInsertResult *out, unsigned *key, int unused);
};

ServiceHubImpl *FUN_0041E250();

struct UserNamePair
{
    int a;
    const char *b;
};

typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry> DefinitionMap;

template <> void eastl::string::RangeInitialize(const char *, const char *);

template <> eastl::pair<DefinitionMap::iterator, bool> DefinitionMap::insert(const DefinitionMap::value_type &);

void __fastcall FUN_00441010(Fesl::AchievementManagerImpl *);

namespace Fesl
{
template <class Node> static __forceinline Node *AllocateNodes(IntrusiveList &pool, unsigned count)
{
    unsigned size = count * sizeof(Node);
    Node *const first = static_cast<Node *>(pool.Append(size));
    unsigned remaining = count - 1;
    if (remaining > 0)
    {
        Node *node = first;
        do
        {
            if (node)
                new (node) Node;
            node->next = node + 1;
            ++node;
        } while (--remaining);
    }

    Node *last = &first[count - 1];
    if (last)
        new (last) Node;
    first[count - 1].next = 0;
    return first;
}

static __forceinline PoolNode *TakeFreeNode(PoolNodeList *list)
{
    if (!list->freeCount)
    {
        if (list->growth <= 0)
            return 0;
        list->freeHead = list->CreateNodes(list->growth);
        list->freeCount += list->growth;
    }
    PoolNode *node = list->freeHead;
    list->freeHead = node->next;
    return node;
}

static __forceinline PoolNode *TakeFreeNode(UserCallbackList *list)
{
    if (!list->freeCount)
    {
        if (list->growth <= 0)
            return 0;
        list->freeHead = list->CreateNodes(list->growth);
        list->freeCount += list->growth;
    }
    PoolNode *node = list->freeHead;
    list->freeHead = node->next;
    return node;
}

} // namespace Fesl

struct FeslU04Entry
{
    int key, unk;
    __int64 pair;
};

// Placement construction emits the node interface's deleting destructor.
// FUNCTION: 0x00422490 Fesl::PoolNode::`scalar deleting destructor'
// FUNCTION: 0x00442950 Fesl::PointerPoolNode::`scalar deleting destructor'

#pragma inline_depth(0)

// FUNCTION: 0x00442230 Fesl::UserKey::`scalar deleting destructor'
// FUNCTION: 0x004424B0 Fesl::UserKey::UserKey
// FUNCTION: 0x004424E0 Fesl::UserKey::~UserKey
void EmitUserKey(void *p, __int64 a, __int64 b)
{
    Fesl::UserKey *k = new (p) Fesl::UserKey(a, b);
    k->~UserKey();
}

#pragma inline_depth()

namespace Fesl
{
// FUNCTION: 0x00442250
UserKeySet::Iterator UserKeySet::Find(const UserKey &key)
{
    const UserKey *needle = &key;
    FeslTreeNode *end = &sentinel;
    FeslTreeNode *node = sentinel.mpNodeParent;
    FeslTreeNode *found = &sentinel;
    while (node)
    {
        if (!(static_cast<Node *>(node)->value < *needle))
        {
            found = node;
            node = node->mpNodeLeft;
        }
        else
        {
            node = node->mpNodeRight;
        }
    }
    if (found != end && !(*needle < static_cast<Node *>(found)->value))
        return Iterator(found);
    return Iterator(end);
}

} // namespace Fesl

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

namespace Fesl
{
// Initializes the empty tree: zeroed anchor pointing at itself, no nodes.
// FUNCTION: 0x004422F0
TempIdSet::TempIdSet(const ContainerAllocator &allocator) : sentinel(), count(0), allocator(allocator)
{
    sentinel.mpNodeRight = &sentinel;
    sentinel.mpNodeLeft = &sentinel;
    sentinel.mpNodeParent = 0;
    sentinel.mColor = 0;
    count = 0;
}

} // namespace Fesl

#pragma inline_depth(0)

// FUNCTION: 0x00442330
void Fesl::UserKeySet::FUN_00442330(FeslTreeNode *node)
{
    while (node)
    {
        FUN_00442330(node->mpNodeRight);
        FeslTreeNode *next = node->mpNodeLeft;
        static_cast<Node *>(node)->value.UserKey::~UserKey();
        allocator.Free(node, sizeof(Node));
        node = next;
    }
}

#pragma inline_depth()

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

namespace Fesl
{
// FUNCTION: 0x00442400
UserKeySet::InsertResult UserKeySet::Insert(const UserKey &key, int unused)
{
    FeslTreeNode *node = sentinel.mpNodeParent;
    FeslTreeNode *parent = &sentinel;
    bool less = true;
    while (node)
    {
        less = key < static_cast<Node *>(node)->value;
        parent = node;
        node = less ? node->mpNodeLeft : node->mpNodeRight;
    }
    node = parent;
    if (less)
    {
        if (parent != sentinel.mpNodeLeft)
        {
            parent = FUN_00421120(parent);
        }
        else
        {
            Iterator inserted = FUN_00442370(node, key, false);
            return InsertResult(inserted.node, true);
        }
    }
    if (static_cast<Node *>(parent)->value < key)
    {
        Iterator inserted = FUN_00442370(node, key, false);
        return InsertResult(inserted.node, true);
    }
    return InsertResult(parent, false);
}

// FUNCTION: 0x004424F0
bool UserKey::operator<(const UserKey &other) const
{
    if (highKey < other.highKey)
        return true;
    return highKey == other.highKey && lowKey < other.lowKey;
}

// FUNCTION: 0x00442550 Fesl::UserManager::`scalar deleting destructor'

// FUNCTION: 0x00442580
void UserManagerImpl::SetCurrentUser(const char *source, unsigned __int64 id)
{
    char *name = unk34;
    if (!source)
        *name = 0;
    else
        strncpy(name, source, 0x80);
    _ReadWriteBarrier();
    unkB8 = id;
}

// FUNCTION: 0x004425C0
void PoolNodeList::Append(void *value, bool release)
{
    PoolNode *previous = 0;
    PoolNode *node = head;
    while (node)
    {
        if (!compareByValue && node->GetValue() != value)
        {
            // Continue past a different pointer when pointer comparison is selected.
        }
        else if (!compareByValue || memcmp(node->GetValue(), value, 4) == 0)
        {
            break;
        }
        previous = node;
        node = node->next;
    }
    if (node)
    {
        if (release)
            node->ReleaseValue();
        if (previous)
            previous->next = node->next;
        else
            head = node->next;
        if (tail == node)
            tail = previous;
        node->next = freeHead;
        --count;
        ++freeCount;
        freeHead = node;
    }
}

// FUNCTION: 0x00442710
UserInfo *UserManagerImpl::FUN_00442710(__int64 id)
{
    UserInfo *result = 0;
    if (id <= 0)
        return result;
    PoolNode *node = entries.head;
    while (node && !result)
    {
        UserInfo *entry = 0;
        if (node)
        {
            entry = static_cast<UserInfo *>(node->GetValue());
            node = node->next;
        }
        if (entry->GetUnk88() == static_cast<unsigned __int64>(id))
            result = entry;
    }
    return result;
}

// FUNCTION: 0x00442770
UserInfo *UserManagerImpl::FUN_00442770(const char *name)
{
    UserInfo *result = 0;
    if (!name || !*name)
        return 0;
    PoolNode *node = entries.head;
    if (node)
    {
        PoolNode *current = node;
        while (current && !result)
        {
            UserInfo *entry = 0;
            if (current)
            {
                entry = static_cast<UserInfo *>(current->GetValue());
                current = current->next;
            }
            if (strcmp(entry->GetUnk04(), name) == 0)
                result = entry;
        }
    }
    return result;
}

// FUNCTION: 0x00442810
UserInfo *UserManagerImpl::FUN_00442810(const unsigned *key)
{
    UserInfo *result = 0;
    if (!key)
        return 0;
    PoolNode *node = entries.head;
    while (node && !result)
    {
        UserInfo *entry = 0;
        if (node)
        {
            entry = static_cast<UserInfo *>(node->GetValue());
            node = node->next;
        }
        unsigned words[2];
        entry->GetSessionId(words);
        if ((words[1] | words[0]) && words[0] == key[0] && words[1] == key[1])
            result = entry;
    }
    return result;
}

// Searches the list at +0x18 for the entry whose slot-3 value (GetUnkAC) equals value.
// FUNCTION: 0x00442890
UserInfo *UserManagerImpl::FUN_00442890(int value)
{
    UserInfo *result = 0;
    PoolNode *node = entries.head;
    if (node)
    {
        PoolNode *current = node;
        while (current && !result)
        {
            UserInfo *entry = 0;
            if (current)
            {
                entry = static_cast<UserInfo *>(current->GetValue());
                current = current->next;
            }
            if (entry->GetUnkAC() == value)
                result = entry;
        }
    }
    return result;
}

// FUNCTION: 0x004428E0
void PoolNodeList::Clear()
{
    while (count > 0)
        Append(head->GetValue(), true);
    growth = 0;
    count = 0;
    head = 0;
    tail = 0;
    freeHead = 0;
    freeCount = 0;
    pool.Clear();
}

// FUNCTION: 0x00442930
void PointerPoolNode::ReleaseValue()
{
    value = 0;
}

// FUNCTION: 0x00442940
void CallbackPoolNode::ReleaseValue()
{
    GetValue();
}

} // namespace Fesl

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
    memcpy(data, source.data, sizeof(data));
    active = source.active;
    return *this;
}

namespace Fesl
{
// FUNCTION: 0x00442A50 Fesl::PoolNodeList::`scalar deleting destructor'

}

// FUNCTION: 0x00442A80
Fesl::PoolNode *Fesl::PoolNodeList::CreateNodes(unsigned count)
{
    if (ownsValues)
        return AllocateNodes<PointerPoolNode>(pool, count);
    return AllocateNodes<RecordPoolNode>(pool, count);
}

namespace Fesl
{
// FUNCTION: 0x00442B40
PoolNode *UserCallbackList::CreateNodes(unsigned count)
{
    if (ownsValues)
        return AllocateNodes<PointerPoolNode>(pool, count);
    return AllocateNodes<CallbackPoolNode>(pool, count);
}

// FUNCTION: 0x00442BF0 Fesl::UserCallbackList::`scalar deleting destructor'

// FUNCTION: 0x00442C20
void *PoolNodeList::SetAt(int index, const void *value)
{
    PoolNode *node = TakeFreeNode(this);
    if (!node)
        return 0;

    PoolNode *previous;
    if (index < 0 || index >= count)
    {
        previous = tail;
    }
    else if (index == 0)
    {
        previous = 0;
    }
    else
    {
        previous = head;
        int i = 0;
        while (previous && i < index)
        {
            previous = previous->next;
            ++i;
        }
    }

    if (head && previous)
    {
        node->next = previous->next;
        previous->next = node;
    }
    else
    {
        node->next = head;
        head = node;
    }
    if (!tail || previous == tail)
        tail = node;
    node->SetValue(value);
    ++count;
    --freeCount;
    return node->GetValue();
}

// FUNCTION: 0x00442CE0
void *UserCallbackList::SetAt(int index, const void *value)
{
    PoolNode *node = TakeFreeNode(this);
    if (!node)
        return 0;

    PoolNode *previous;
    if (index < 0 || index >= count)
    {
        previous = tail;
    }
    else if (index == 0)
    {
        previous = 0;
    }
    else
    {
        previous = head;
        int i = 0;
        while (previous && i < index)
        {
            previous = previous->next;
            ++i;
        }
    }

    if (head && previous)
    {
        node->next = previous->next;
        previous->next = node;
    }
    else
    {
        node->next = head;
        head = node;
    }
    if (!tail || previous == tail)
        tail = node;
    node->SetValue(value);
    ++count;
    --freeCount;
    return node->GetValue();
}

// FUNCTION: 0x00442DA0
void CallbackPoolNode::SetValue(const void *input)
{
    Callback *destination = &value;
    if (destination)
    {
        destination->dispatch = 0;
        destination->receiver = 0;
        destination->plain = 0;
        destination->word3 = 0;
        destination->word4 = 0;
        destination->word5 = 0;
    }
    if (input)
        memcpy(destination, input, sizeof(value));
}

// Resets the buffer pointers to the inline storage.
// FUNCTION: 0x00442DD0
InlinePtrVector *InlinePtrVector::Reset()
{
    void *empty = 0;
    Allocator initialAllocator;
    initialAllocator.Init(empty);
    void **begin = inlineStorage;
    first = static_cast<void **>(empty);
    last = static_cast<void **>(empty);
    limit = static_cast<void **>(empty);
    Allocator *target = &allocator;
    initialAllocator.storage = begin;
    target->Init(&initialAllocator);
    target->storage = initialAllocator.storage;
    last = begin;
    first = begin;
    limit = begin + 8;
    return this;
}

} // namespace Fesl

struct FeslTreeCopyHelper
{
    char pad[0x18];
    Fesl::ContainerAllocator allocator;
    __forceinline Fesl::UserKeySet::Node *DoCreateNode(const Fesl::UserKey &val)
    {
        Fesl::UserKeySet::Node *node = static_cast<Fesl::UserKeySet::Node *>(allocator.Allocate(sizeof(*node), 0));
        new (&node->value) Fesl::UserKey(val);
        return node;
    }
    Fesl::UserKeySet::Node *CloneNode(Fesl::UserKeySet::Node *src, Fesl::UserKeySet::Node *parent);
};

// FUNCTION: 0x00442E20
Fesl::UserKeySet::Node *FeslTreeCopyHelper::CloneNode(Fesl::UserKeySet::Node *src, Fesl::UserKeySet::Node *parent)
{
    Fesl::UserKeySet::Node *node = DoCreateNode(src->value);
    node->mpNodeRight = 0;
    node->mpNodeLeft = 0;
    node->mpNodeParent = parent;
    node->mColor = src->mColor;
    return node;
}

// From src/ThirdParty_Fesl/0x00442E80_FUN_00442E80.cpp
// FUNCTION: 0x00442E80
int Fesl::UserKeySet::Erase(const UserKey &key)
{
    Iterator it = Find(key);
    Node *node = static_cast<Node *>(it.node);
    if (node != &sentinel)
    {
        count = count - 1;
        FUN_004210E0(node);
        FUN_00425630(node, &sentinel);
        node->value.UserKey::~UserKey();
        allocator.Free(node, sizeof(Node));
        return 1;
    }
    return 0;
}

// Copies a tree branch and links its nodes to their new parents.
// From src/ThirdParty_Fesl/0x00442EE0_FUN_00442EE0.cpp
// FUNCTION: 0x00442EE0
FeslTreeNode *Fesl::UserKeySet::FUN_00442EE0(FeslTreeNode *srcNode, FeslTreeNode *parentNode)
{
    Node *src = static_cast<Node *>(srcNode);
    Node *parent = static_cast<Node *>(parentNode);
    Node *root = reinterpret_cast<FeslTreeCopyHelper *>(this)->CloneNode(src, parent);
    if (src->mpNodeRight)
        root->mpNodeRight = FUN_00442EE0(src->mpNodeRight, root);
    Node *p = static_cast<Node *>(src->mpNodeLeft);
    Node *prev = root;
    if (p)
    {
        do
        {
            Node *n = static_cast<Node *>(allocator.Allocate(sizeof(Node), 0));
            UserKey *value = &n->value;
            if (value)
                new (value) UserKey(p->value);
            n->mpNodeRight = 0;
            n->mpNodeLeft = 0;
            n->mpNodeParent = prev;
            n->mColor = p->mColor;
            prev->mpNodeLeft = n;
            if (p->mpNodeRight)
                n->mpNodeRight = FUN_00442EE0(p->mpNodeRight, n);
            p = static_cast<Node *>(p->mpNodeLeft);
            prev = n;
        } while (p);
    }
    return root;
}

// FUNCTION: 0x00442F90
void KeyTree::Insert(KeyInsertResult *out, unsigned *key, int unused)
{
    KeyTreeNode *parent = static_cast<KeyTreeNode *>(&sentinel);
    KeyTreeNode *node = static_cast<KeyTreeNode *>(sentinel.mpNodeParent);
    bool less = true;
    while (node)
    {
        parent = node;
        less = *key < node->key;
        node = static_cast<KeyTreeNode *>(less ? node->mpNodeLeft : node->mpNodeRight);
    }
    KeyTreeNode *insertionParent = parent;
    if (less)
    {
        if (parent != static_cast<KeyTreeNode *>(sentinel.mpNodeLeft))
        {
            parent = static_cast<KeyTreeNode *>(FUN_00421120(parent));
        }
        else
        {
            int side = parent != static_cast<KeyTreeNode *>(&sentinel) && *key >= parent->key;
            KeyTreeNode *n = static_cast<KeyTreeNode *>(allocator.Allocate(sizeof(KeyTreeNode), 0));
            if (&n->key)
                n->key = *key;
            FUN_00421200(n, parent, &sentinel, side);
            ++count;
            out->node = n;
            out->inserted = true;
            return;
        }
    }
    if (parent->key < *key)
    {
        int side = insertionParent != static_cast<KeyTreeNode *>(&sentinel) && *key >= insertionParent->key;
        KeyTreeNode *n = static_cast<KeyTreeNode *>(allocator.Allocate(sizeof(KeyTreeNode), 0));
        if (&n->key)
            n->key = *key;
        FUN_00421200(n, insertionParent, &sentinel, side);
        ++count;
        out->node = n;
        out->inserted = true;
        return;
    }
    out->node = parent;
    out->inserted = false;
}

namespace Fesl
{
// Initializes the entry and callback pools with their respective growth counts.
// FUNCTION: 0x004430B0
UserManagerImpl::UserManagerImpl(ServiceHubImpl *)
{
    UserRecordList *__restrict entryPool = &entries;
    UserCallbackList *__restrict callbackPool = &callbacks;
    entryPool->Clear();
    entryPool->ownsValues = false;
    entryPool->compareByValue = false;
    entryPool->growth = 10;
    entryPool->freeHead = entryPool->CreateNodes(10);
    entryPool->freeCount = 10;
    callbackPool->Clear();
    callbackPool->ownsValues = false;
    callbackPool->compareByValue = false;
    callbackPool->growth = 5;
    callbackPool->freeHead = callbackPool->CreateNodes(5);
    callbackPool->freeCount = 5;
    unk30 = 0;
    unk34[0] = 0;
    unkB8 = 0;
}

// FUNCTION: 0x004431A0
void *UserManagerImpl::GetCurrentUser()
{
    return unk30;
}

// FUNCTION: 0x004431B0
void UserManagerImpl::vf38(__int64 *pairs, unsigned count, const int *values)
{
    vf34(pairs, count, 0, values);
}

// FUNCTION: 0x004431D0
void UserManagerImpl::vf40(const char **a, unsigned count, const int *values)
{
    vf3C(a, count, 0, values);
}

// FUNCTION: 0x004431F0
char *UserManagerImpl::FUN_004431F0()
{
    return unk34;
}

// FUNCTION: 0x00443200
__int64 UserManagerImpl::vf30()
{
    return unkB8;
}

// Clears both pools before their destructors run.
// FUNCTION: 0x00443210
UserManagerImpl::~UserManagerImpl()
{
    UserCallbackList *__restrict callbackPool = &callbacks;
    callbackPool->Clear();
    UserRecordList *__restrict entryPool = &entries;
    entryPool->Clear();
    unk30 = 0;
}

// Searches the list for an object and updates its tree and registration.
// FUNCTION: 0x004432C0
void UserManagerImpl::FUN_004432C0(UserKey *value, UserInfo *entry)
{
    if (entry && value)
    {
        PoolNodeList *list = &entries;
        if (list->head)
        {
            PoolNode *node = list->head;
            do
            {
                UserRecordEntry *found = 0;
                if (node)
                {
                    found = static_cast<UserRecordEntry *>(node->GetValue());
                    node = node->next;
                }
                if (static_cast<void *>(entry) == found)
                {
                    found->keys.Erase(*value);
                    listeners.Notify3(&UserManagerListener::vf08, static_cast<void *>(value),
                                      static_cast<void *>(&entry), 1);
                    if (found->keys.Count() == 0)
                        list->Append(found, true);
                    return;
                }
            } while (node);
        }
    }
}

} // namespace Fesl

// FUNCTION: 0x00443350
void Fesl::UserManagerImpl::FUN_00443350(const unsigned char **packets, unsigned count)
{
    if (packets)
    {
        for (unsigned i = 0; i < count; ++i)
        {
            UserKey local(7, 0);
            FUN_004432C0(&local, reinterpret_cast<UserInfo *>(const_cast<unsigned char *>(packets[i])));
        }
    }
}

namespace Fesl
{
// FUNCTION: 0x004433C0
UserKeySet &UserKeySet::operator=(const UserKeySet &other)
{
    if (this != &other)
    {
        FUN_00442330(sentinel.mpNodeParent);
        sentinel.mpNodeRight = &sentinel;
        sentinel.mpNodeLeft = &sentinel;
        sentinel.mpNodeParent = 0;
        sentinel.mColor = 0;
        count = 0;
        if (other.sentinel.mpNodeParent)
        {
            FeslTreeNode *root = FUN_00442EE0(other.sentinel.mpNodeParent, &sentinel);
            sentinel.mpNodeParent = root;
            FeslTreeNode *node = sentinel.mpNodeParent;
            while (node->mpNodeRight)
                node = node->mpNodeRight;
            sentinel.mpNodeRight = node;
            node = sentinel.mpNodeParent;
            while (node->mpNodeLeft)
                node = node->mpNodeLeft;
            sentinel.mpNodeLeft = node;
            count = other.count;
        }
    }
    return *this;
}

} // namespace Fesl

// FUNCTION: 0x00443450
Fesl::UserRecordEntry::UserRecordEntry()
{
}

namespace Fesl
{
// Copies the tree and its associated allocator state.
// FUNCTION: 0x004434C0
UserKeySet::UserKeySet(const UserKeySet &other) : sentinel(), count(0), allocator(other.allocator)
{
    sentinel.mpNodeRight = &sentinel;
    sentinel.mpNodeLeft = &sentinel;
    sentinel.mpNodeParent = 0;
    sentinel.mColor = 0;
    count = 0;
    if (other.sentinel.mpNodeParent)
    {
        FeslTreeNode *root = FUN_00442EE0(other.sentinel.mpNodeParent, &sentinel);
        sentinel.mpNodeParent = root;
        sentinel.mpNodeRight = MinNode(sentinel.mpNodeParent);
        sentinel.mpNodeLeft = MaxNode(sentinel.mpNodeParent);
        count = other.count;
    }
}

} // namespace Fesl

// FUNCTION: 0x00443550
Fesl::UserManagerImpl *FUN_00443550(ServiceHubImpl *hub)
{
    void *memory = FUN_0041E210(sizeof(Fesl::UserManagerImpl));
    if (memory)
        return new (memory) Fesl::UserManagerImpl(hub);
    return 0;
}

namespace Fesl
{
// FUNCTION: 0x00443580 Fesl::UserManagerImpl::`scalar deleting destructor'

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

namespace Fesl
{
// Finds or creates an entry and adds a value to its tree, notifying on insertion.
// FUNCTION: 0x00443630
UserInfo *UserManagerImpl::FUN_00443630(UserKey *value, __int64 id, const char *name)
{
    if (!value || id < 0)
        return 0;

    bool inserted = false;
    PoolNode *head = entries.head;
    UserRecordEntry *entry;
    if (head)
    {
        PoolNode *node = head;
        do
        {
            entry = 0;
            if (node)
            {
                entry = static_cast<UserRecordEntry *>(node->GetValue());
                node = node->next;
            }
            if (id > 0 && static_cast<__int64>(entry->user.GetUnk88()) == id)
                goto found;
            if (strcmp(entry->user.GetUnk04(), name) == 0)
                goto found;
        } while (node);
    }
    entry = static_cast<UserRecordEntry *>(entries.SetAt(-1, 0));
found:
    entry->user.SetNameAndId(name, static_cast<int>(id), static_cast<int>(static_cast<unsigned __int64>(id) >> 32));
    {
        bool absent;
        {
            UserKeySet::Iterator it = entry->keys.Find(*value);
            absent = (it.node == entry->keys.EndNode());
        }
        if (absent)
        {
            int flag;
            *(bool *)&flag = false;
            entry->keys.Insert(*value, flag);
            inserted = true;
        }
    }
    if (!value->highKey)
        unk30 = entry;
    if (inserted)
    {
        UserRecordEntry *notified = entry;
        listeners.Notify3(&UserManagerListener::vf04, static_cast<void *>(value), static_cast<void *>(&notified), 1);
    }
    return &entry->user;
}

void UserManagerImpl::vf48(int, int, int)
{
}

// FUNCTION: 0x00443790
void UserManagerImpl::vf10(UserKey *value, UserInfo *entry)
{
    if (value->highKey >= 0x10000)
        FUN_004432C0(value, entry);
}

// FUNCTION: 0x004437C0
void UserManagerImpl::UpdateUserInfo(UserKey *value, __int64 id, const char *name)
{
    FUN_00443630(value, id, name);
    _ReadWriteBarrier();
}

// Searches the user list for a matching user and key.
// FUNCTION: 0x004437E0
bool UserManagerImpl::vf14(const UserKey *key, const UserInfo *user)
{
    if (user && key)
    {
        TempIdSet visited((ContainerAllocator("EASTL set")));
        PoolNode *node = entries.head;
        while (node)
        {
            UserRecordEntry *entry = 0;
            if (node)
            {
                entry = static_cast<UserRecordEntry *>(node->GetValue());
                node = node->next;
            }
            if (user == &entry->user)
            {
                UserKeySet keys(entry->keys);
                UserKeySet::Iterator found = keys.Find(*key);
                if (found.node != keys.EndNode())
                    return true;
            }
        }
    }
    return false;
}

// Delivers the resolved users to the callback registered for this response.
// FUNCTION: 0x004438B0
void UserManagerImpl::FUN_004438B0(TxnPacket *response, int)
{
    UserInfoListReader list;
    list.Init(response);
    unsigned count = list.GetCount();
    UserInfo **users = 0;
    unsigned used = 0;
    if (!response->HasError() && count > 0)
    {
        users = static_cast<UserInfo **>(Allocator::GetInstance()->vf07_Allocate(count * sizeof(*users), 2));
        for (unsigned i = 0; i < count; ++i)
        {
            UserInfoRecord info;
            if (list.ReadAt(i, &info))
            {
                UserInfo *user = FUN_00442710(info.userId);
                if (!user)
                {
                    UserKey key(7, 0);
                    user = FUN_00443630(&key, info.userId, info.name);
                    static_cast<UserInfoImpl *>(user)->SetSessionId(
                        static_cast<int>(info.masterUserId),
                        static_cast<int>(static_cast<unsigned __int64>(info.masterUserId) >> 32));
                }
                if (user)
                    users[used++] = user;
            }
        }
    }
    PoolNode *node = callbacks.head;
    unsigned id = response->GetUnk24();
    while (node)
    {
        typedef CallbackPoolNode::Callback Callback;
        Callback *callback = static_cast<Callback *>(node->GetValue());
        if (callback->id == id)
        {
            callback = static_cast<Callback *>(node->GetValue());
            if (callback)
            {
                if (callback->dispatch || callback->plain)
                {
                    int status = response->GetStatus();
                    if (callback->dispatch)
                        callback->dispatch(callback, status, users, used);
                    else if (callback->plain)
                        callback->plain(status, users, used);
                }
                callbacks.Append(callback, true);
            }
            break;
        }
        node = node->next;
    }
    if (users)
        Allocator::GetInstance()->vf08_Free(users, 2);
}

} // namespace Fesl

// FUNCTION: 0x00443A90
void Fesl::RecordPoolNode::ReleaseValue()
{
    UserRecordEntry *object = static_cast<UserRecordEntry *>(static_cast<PoolNode *>(this)->GetValue());
    object->keys.~UserKeySet();
    object->user.UserInfoImpl::~UserInfoImpl();
}

namespace Fesl
{
// FUNCTION: 0x00443AC0
UserInfo *UserManagerImpl::vf0C(UserKey *value, __int64 id, const char *name)
{
    if (value->highKey >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

// FUNCTION: 0x00443B00
UserInfo *UserManagerImpl::vf08(UserKey *value, __int64 id, const char *name, __int64 unused)
{
    if (value->highKey >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

// FUNCTION: 0x00443B40
UserInfo *UserManagerImpl::vf04(UserKey *value, __int64 id, const char *name, float unused)
{
    if (value->highKey >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

} // namespace Fesl

#pragma pointers_to_members(full_generality, multiple_inheritance)

// FUNCTION: 0x00443B80
void Fesl::UserManagerImpl::FUN_00443B80(TxnPacket *request, const int *values)
{
    int *out = static_cast<int *>(callbacks.SetAt(-1, 0));
    void (UserManagerImpl::*method)(TxnPacket *, int) = &UserManagerImpl::FUN_004438B0;
    AccountService *service = static_cast<AccountService *>(FUN_0041E250()->GetService0());
    TransactorImpl *transactor = service->vf00();
    transactor->SendWithCallback(request, MemberCallback(this, method), 0, 10000);
    out[6] = request->GetUnk24();
    const int *p = values;
    out[0] = p[0];
    out[1] = p[1];
    out[2] = p[2];
    out[3] = p[3];
    out[4] = p[4];
    out[5] = p[5];
}

// FUNCTION: 0x00443C30
void Fesl::RecordPoolNode::SetValue(const void *input)
{
    UserRecordEntry *state = reinterpret_cast<UserRecordEntry *>(storage);
    new (state) UserRecordEntry();
    if (input)
    {
        const UserRecordEntry *src = static_cast<const UserRecordEntry *>(input);
        state->user = src->user;
        state->keys = src->keys;
    }
}

// From src/ThirdParty_Fesl/0x00443C70_FUN_00443C70.cpp
// FUNCTION: 0x00443C70
void Fesl::UserManagerImpl::vf44(__int64 *a, unsigned count, const int *values)
{
    int size = (count + 8) * 32;
    char *p = static_cast<char *>(Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2));
    TxnPacket src(p, size);
    static_cast<AccountService *>(FUN_0041E250()->GetService0())->vf28(&src, 0, 0, 0, 0, a, count);
    FUN_00443B80(&src, values);
    Fesl::Allocator::GetInstance()->vf08_Free(p, 2);
}

// Submits a list of pairs, optionally with keys, using temporary allocated
// storage.
// From src/ThirdParty_Fesl/0x00443D00_FUN_00443D00.cpp
// FUNCTION: 0x00443D00
void Fesl::UserManagerImpl::vf34(__int64 *pairs, unsigned count, int *keys, const int *values)
{
    int fieldsStorage[sizeof(TxnPacket) / sizeof(int)];
    TxnPacket *fields = reinterpret_cast<TxnPacket *>(fieldsStorage);
    if (!keys)
    {
        unsigned size = (count + 8) * 32;
        char *buffer = static_cast<char *>(Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2));
        new (fields) TxnPacket(buffer, size);
        static_cast<AccountService *>(FUN_0041E250()->GetService0())->vf28(fields, pairs, count, 0, 0, 0, 0);
        FUN_00443B80(fields, values);
        Fesl::Allocator::GetInstance()->vf08_Free(buffer, 2);
    }
    else
    {
        unsigned size = (count + 9) * 32;
        char *buffer = static_cast<char *>(Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2));
        new (fields) TxnPacket(buffer, size);
        FeslU04Entry *entries =
            static_cast<FeslU04Entry *>(Fesl::Allocator::GetInstance()->vf07_Allocate(count * 16, 2));
        unsigned i = 0;
        if (i < count)
        {
            FeslU04Entry *entry = entries;
            do
            {
                entry->key = keys[i];
                entry->pair = pairs[i];
                ++i;
                ++entry;
            } while (i < count);
        }
        static_cast<AccountService *>(FUN_0041E250()->GetService0())
            ->vf24(fields, reinterpret_cast<unsigned *>(entries), count, 0, 0);
        FUN_00443B80(fields, values);
        Fesl::Allocator::GetInstance()->vf08_Free(entries, 2);
        Fesl::Allocator::GetInstance()->vf08_Free(buffer, 2);
    }
    fields->~TxnPacket();
}

// From src/ThirdParty_Fesl/0x00443E60_FUN_00443E60.cpp
// Builds a request from one or two arrays and submits it.
// FUNCTION: 0x00443E60
void Fesl::UserManagerImpl::vf3C(const char **a, unsigned count, int *b, const int *values)
{
    int fieldsStorage[sizeof(TxnPacket) / sizeof(int)];
    TxnPacket *fields = reinterpret_cast<TxnPacket *>(fieldsStorage);
    char *mem;
    if (!b)
    {
        unsigned size = count * 0x50 + 0x100;
        mem = static_cast<char *>(Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2));
        new (fields) TxnPacket(mem, size);
        static_cast<AccountService *>(FUN_0041E250()->GetService0())->vf28(fields, 0, 0, a, count, 0, 0);
        FUN_00443B80(fields, values);
    }
    else
    {
        unsigned size = count * 0x70 + 0x100;
        mem = static_cast<char *>(Fesl::Allocator::GetInstance()->vf07_Allocate(size, 2));
        new (fields) TxnPacket(mem, size);
        UserNamePair *pairs = static_cast<UserNamePair *>(Fesl::Allocator::GetInstance()->vf07_Allocate(count * 8, 2));
        for (unsigned i = 0; i < count; i++)
        {
            pairs[i].a = b[i];
            pairs[i].b = a[i];
        }
        static_cast<AccountService *>(FUN_0041E250()->GetService0())
            ->vf24(fields, 0, 0, reinterpret_cast<const char **>(pairs), count);
        FUN_00443B80(fields, values);
        Fesl::Allocator::GetInstance()->vf08_Free(pairs, 2);
    }
    Fesl::Allocator::GetInstance()->vf08_Free(mem, 2);
    fields->~TxnPacket();
}

namespace
{
// Unreferenced EA FESL Plasma association list and PlayNow/matchmaking static
// string-pointer tables emitted in this TU's .data/.rdata region
// (GOG .data 0x00BF1E1C..0x00BF1E90, .rdata 0x00AE581C..0x00AE594B).
static const char *s_plasmaAssociationLists[] = {
    "PlasmaMute",
    "PlasmaBlock",
    "PlasmaFriends",
    "PlasmaRecentPlayers",
};

static const char *s_playNowMatchmakingStrings[] = {
    "props.{games}.[]",
    "props.{games}",
    "lid",
    "gid",
    "fit",
    "avgFit",
    "resultType",
    "NOMATCH",
    "NOSERVER",
    "JOIN",
    "LIST",
    "CREATE",
    "CREATE_PROXY",
    "props.{A-",
    "}",
    "props.{availableServerCount}",
    "availableServerCount",
    "normal",
    "matchunusedserver",
    "ABSTAIN",
    "RANDOM",
    "ANY",
    "=,:{}",
};
} // namespace
