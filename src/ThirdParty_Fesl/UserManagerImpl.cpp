// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/UserManagerImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_00442250.h"
#include "Fesl/FeslUnknown_004422B0.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/FeslUnknown_004425C0.h"
#include "Fesl/FeslUnknown_00442930.h"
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
#include <new>
#include <string.h>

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

// VC8 emits these member deleting destructors when it constructs the manager.
// FUNCTION: 0x00433920 Fesl::ListenerList::`scalar deleting destructor'
// FUNCTION: 0x00442550 Fesl::UserManager::`scalar deleting destructor'
// FUNCTION: 0x00442A50 Fesl::PoolNodeList::`scalar deleting destructor'
// FUNCTION: 0x00442BF0 Fesl::UserCallbackList::`scalar deleting destructor'
// FUNCTION: 0x00443580 Fesl::UserManagerImpl::`scalar deleting destructor'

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

// FUNCTION: 0x00442B40
PoolNode *UserCallbackList::CreateNodes(unsigned count)
{
    if (ownsValues)
        return AllocateNodes<PointerPoolNode>(pool, count);
    return AllocateNodes<CallbackPoolNode>(pool, count);
}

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

void UserManagerImpl::vf48(int, int, int)
{
}

} // namespace Fesl
