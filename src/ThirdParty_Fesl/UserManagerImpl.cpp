// The original translation unit of the object 0x004424B0..0x00443FC0 (Fesl user manager),
// compiled with /Ob2 like the other Fesl library objects (0x00442230..0x004424AF live in UserKeySet.cpp).

// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_004425C0.h"
#include "Fesl/FeslUnknown_00442930.h"
#include "Fesl/FeslUnknown_00443A90.h"
#include <new>
#include "Fesl/FeslUnknown_004424B0.h"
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
ServiceHubImpl *FUN_0041E250();
eastl::rbtree_node_base *FUN_004210E0(eastl::rbtree_node_base *node);

typedef Fesl::UserKeySet::base_type UserKeyTree;
typedef Fesl::TempIdSet::base_type UserInfoTree;

// Defined in the preceding object (UserKeySet.cpp, 0x00442230..0x004424AF).
template <> UserKeyTree::iterator UserKeyTree::find(const Fesl::UserKey &);
template <> void UserInfoTree::DoNukeSubtree(UserInfoTree::node_type *);
template <> UserInfoTree::rbtree(const UserInfoTree::allocator_type &);
template <> void UserKeyTree::DoNukeSubtree(UserKeyTree::node_type *);
template <> UserKeyTree::iterator UserKeyTree::DoInsertValueImpl(UserKeyTree::node_type *, const Fesl::UserKey &, bool);
template <>
eastl::pair<UserKeyTree::iterator, bool> UserKeyTree::DoInsertValue(const Fesl::UserKey &, eastl::true_type);

// Avoid emitting duplicate DoFreeNode/~rbtree_node<UserKey> COMDATs (which differ in ~UserKey inlining
// from UserKeySet.cpp's copy and would trip comdat_gate's dtor_odr check), and call FUN_004210E0
// (FeslCore.cpp's symbol for 0x004210E0) so no RBTreeIncrement COMDAT or name split is introduced.
template <> inline UserKeyTree::iterator UserKeyTree::erase(UserKeyTree::iterator position)
{
    const iterator iErase(position);
    --mnSize;
    position.mpNode = static_cast<node_type *>(FUN_004210E0(position.mpNode));
    eastl::RBTreeErase(iErase.mpNode, &mAnchor);
    iErase.mpNode->mValue.Fesl::UserKey::~UserKey();
    mAllocator.deallocate(iErase.mpNode, sizeof(node_type));
    return position;
}

#pragma intrinsic(_ReadWriteBarrier)

struct UserNamePair
{
    int a;
    const char *b;
};

struct FeslU04Entry
{
    int key, unk;
    __int64 pair;
};

// Placement construction emits the node interface's deleting destructors.
// FUNCTION: 0x00422490 Fesl::PoolNode::`scalar deleting destructor'
// FUNCTION: 0x00442930 Fesl::PointerPoolNode::ReleaseValue
// FUNCTION: 0x00442940 Fesl::ValuePoolNode<Fesl::UserCallbackEntry>::ReleaseValue
// FUNCTION: 0x00442950 Fesl::PointerPoolNode::`scalar deleting destructor'
// FUNCTION: 0x00442A50 Fesl::PoolNodeList::`scalar deleting destructor'
// FUNCTION: 0x00442A80 Fesl::PoolList<Fesl::ValuePoolNode<Fesl::UserRecordEntry> >::CreateNodes
// FUNCTION: 0x00442B40 Fesl::PoolList<Fesl::ValuePoolNode<Fesl::UserCallbackEntry> >::CreateNodes
// FUNCTION: 0x00442BF0 Fesl::PoolList<Fesl::ValuePoolNode<Fesl::UserCallbackEntry> >::`scalar deleting destructor'
// FUNCTION: 0x00442C20 Fesl::PoolList<Fesl::ValuePoolNode<Fesl::UserRecordEntry> >::SetAt
// FUNCTION: 0x00442CE0 Fesl::PoolList<Fesl::ValuePoolNode<Fesl::UserCallbackEntry> >::SetAt
// FUNCTION: 0x00442DA0 Fesl::ValuePoolNode<Fesl::UserCallbackEntry>::SetValue
// FUNCTION: 0x00442E20 eastl::rbtree<Fesl::UserKey,Fesl::UserKey,eastl::less<Fesl::UserKey>,eastl::allocator,eastl::use_self<Fesl::UserKey>,0,1>::DoCreateNode
// FUNCTION: 0x00442E80 eastl::set<Fesl::UserKey,eastl::less<Fesl::UserKey>,eastl::allocator>::erase
// FUNCTION: 0x00442EE0 eastl::rbtree<Fesl::UserKey,Fesl::UserKey,eastl::less<Fesl::UserKey>,eastl::allocator,eastl::use_self<Fesl::UserKey>,0,1>::DoCopySubtree
// FUNCTION: 0x00442F90 eastl::rbtree<Fesl::UserInfo *,Fesl::UserInfo *,eastl::less<Fesl::UserInfo *>,eastl::allocator,eastl::use_self<Fesl::UserInfo *>,0,1>::DoInsertValue
// FUNCTION: 0x004431A0 Fesl::UserManagerImpl::GetCurrentUser
// FUNCTION: 0x004431B0 Fesl::UserManagerImpl::vf38
// FUNCTION: 0x004431D0 Fesl::UserManagerImpl::vf40
// FUNCTION: 0x004431F0 Fesl::UserManagerImpl::FUN_004431F0
// FUNCTION: 0x00443200 Fesl::UserManagerImpl::vf30
// FUNCTION: 0x004433C0 eastl::rbtree<Fesl::UserKey,Fesl::UserKey,eastl::less<Fesl::UserKey>,eastl::allocator,eastl::use_self<Fesl::UserKey>,0,1>::operator=
// FUNCTION: 0x004434C0 eastl::rbtree<Fesl::UserKey,Fesl::UserKey,eastl::less<Fesl::UserKey>,eastl::allocator,eastl::use_self<Fesl::UserKey>,0,1>::rbtree
// FUNCTION: 0x00443A90 Fesl::ValuePoolNode<Fesl::UserRecordEntry>::ReleaseValue
// FUNCTION: 0x00443C30 Fesl::ValuePoolNode<Fesl::UserRecordEntry>::SetValue

namespace Fesl
{

// FUNCTION: 0x004424B0
UserKey::UserKey(__int64 a, __int64 b) : lowKey(b), highKey(a)
{
}

// FUNCTION: 0x004424E0
UserKey::~UserKey()
{
}

// FUNCTION: 0x004424F0
bool UserKey::operator<(const UserKey &other) const
{
    if (highKey < other.highKey)
        return true;
    return highKey == other.highKey && lowKey < other.lowKey;
}

// FUNCTION: 0x00442550 Fesl::UserManager::`scalar deleting destructor'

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

// Initializes the entry and callback pools with their respective growth counts.
// FUNCTION: 0x004430B0
UserManagerImpl::UserManagerImpl(ServiceHubImpl *)
{
    entries.Init(10, false, false);
    callbacks.Init(5, false, false);
    unk30 = 0;
    unk34[0] = 0;
    unkB8 = 0;
}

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

// FUNCTION: 0x00442710
UserInfo *UserManagerImpl::FUN_00442710(__int64 id)
{
    UserInfo *result = 0;
    if (id <= 0)
        return result;
    PoolNode *node = entries.head;
    while (node && !result)
    {
        UserInfo *entry = static_cast<UserInfo *>(entries.GetNext(node));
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
            UserInfo *entry = static_cast<UserInfo *>(entries.GetNext(current));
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
        UserInfo *entry = static_cast<UserInfo *>(entries.GetNext(node));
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
            UserInfo *entry = static_cast<UserInfo *>(entries.GetNext(current));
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

// FUNCTION: 0x00442970
UserInfoImpl &UserInfoImpl::operator=(const UserInfoImpl &source)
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

// FUNCTION: 0x00443450
UserRecordEntry::UserRecordEntry()
{
}

// FUNCTION: 0x00443580 Fesl::UserManagerImpl::`scalar deleting destructor'

// Adds every listed owner whose tree holds the value to the given set.
// FUNCTION: 0x004435B0
void UserManagerImpl::FUN_004435B0(UserKey *value, void *setArg)
{
    if (!value)
        return;
    PoolNode *first = entries.head;
    if (first)
    {
        PoolNode *node = first;
        do
        {
            UserRecordEntry *entry = static_cast<UserRecordEntry *>(entries.GetNext(node));
            UserKeySet *tree = &entry->keys;
            UserKeySet::iterator it = tree->find(*value);
            if (it != tree->end())
            {
                UserInfo *user = &entry->user;
                static_cast<TempIdSet *>(setArg)->insert(user);
            }
        } while (node);
    }
}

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
            entry = static_cast<UserRecordEntry *>(entries.GetNext(node));
            if (id > 0 && static_cast<__int64>(entry->user.GetUnk88()) == id)
                goto found;
            if (strcmp(entry->user.GetUnk04(), name) == 0)
                goto found;
        } while (node);
    }
    entry = static_cast<UserRecordEntry *>(entries.Add());
found:
    entry->user.SetNameAndId(name, static_cast<int>(id), static_cast<int>(static_cast<unsigned __int64>(id) >> 32));
    {
        bool absent;
        {
            UserKeySet::iterator it = entry->keys.find(*value);
            absent = (it == entry->keys.end());
        }
        if (absent)
        {
            entry->keys.insert(*value);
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
        TempIdSet visited;
        PoolNode *node = entries.head;
        while (node)
        {
            UserRecordEntry *entry = static_cast<UserRecordEntry *>(entries.GetNext(node));
            if (user == &entry->user)
            {
                UserKeySet keys(entry->keys);
                UserKeySet::iterator found = keys.find(*key);
                if (found != keys.end())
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
        typedef UserCallbackEntry Callback;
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

// FUNCTION: 0x00443C70
void UserManagerImpl::vf44(__int64 *a, unsigned count, const int *values)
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
// FUNCTION: 0x00443D00
void UserManagerImpl::vf34(__int64 *pairs, unsigned count, int *keys, const int *values)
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

// Builds a request from one or two arrays and submits it.
// FUNCTION: 0x00443E60
void UserManagerImpl::vf3C(const char **a, unsigned count, int *b, const int *values)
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

} // namespace Fesl

#pragma pointers_to_members(full_generality, multiple_inheritance)

// FUNCTION: 0x00443B80
void Fesl::UserManagerImpl::FUN_00443B80(TxnPacket *request, const int *values)
{
    int *out = static_cast<int *>(callbacks.Add());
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

namespace Fesl
{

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
                UserRecordEntry *found = static_cast<UserRecordEntry *>(entries.GetNext(node));
                if (static_cast<void *>(entry) == found)
                {
                    found->keys.erase(*value);
                    listeners.Notify3(&UserManagerListener::vf08, static_cast<void *>(value),
                                      static_cast<void *>(&entry), 1);
                    if (found->keys.size() == 0)
                        list->Append(found, true);
                    return;
                }
            } while (node);
        }
    }
}

// FUNCTION: 0x00443350
void UserManagerImpl::FUN_00443350(const unsigned char **packets, unsigned count)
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

} // namespace Fesl
