// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#define FESL_OUT_OF_LINE_0041CC30
#include "Fesl/UserManagerImpl.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/FeslUnknown_004422B0.h"
#include "Fesl/FeslUnknown_00443450.h"
#include "Fesl/UserInfoListReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserInfoRecord.h"
#include "Fesl/FeslUnknown_00442940.h"
#include "Fesl/AllocatorImpl.h"
#include <intrin.h>
#include <new>
#include <string.h>

void *FUN_0041E210(unsigned size);

namespace Fesl
{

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

// VC8 emits these member deleting destructors when it constructs the manager.
// FUNCTION: 0x00433920 Fesl::ListenerList::`scalar deleting destructor'
// FUNCTION: 0x00442550 Fesl::UserManager::`scalar deleting destructor'
// FUNCTION: 0x00442A50 Fesl::PoolNodeList::`scalar deleting destructor'
// FUNCTION: 0x00442BF0 Fesl::UserCallbackList::`scalar deleting destructor'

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

// FUNCTION: 0x00443580 Fesl::UserManagerImpl::`scalar deleting destructor'
// FUNCTION: 0x00443B40
UserInfo *UserManagerImpl::vf04(UserKey *value, __int64 id, const char *name, float unused)
{
    if (value->highKey >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

} // namespace Fesl
