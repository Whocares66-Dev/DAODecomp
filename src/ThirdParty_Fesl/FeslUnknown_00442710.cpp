// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#define FESL_OUT_OF_LINE_0041CC30
#include "Fesl/FeslUnknown_00442710.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/FeslUnknown_004422B0.h"
#include "Fesl/FeslUnknown_00443450.h"
#include "Fesl/FeslUnknown_00421D00.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_0041CC90.h"
#include "Fesl/FeslUnknown_00442940.h"
#include "Fesl/Allocator.h"
#include <intrin.h>
#include <new>
#include <string.h>

void *FUN_0041E210(unsigned size);

namespace Fesl
{

// FUNCTION: 0x00442580
void FeslUnknown_00442710::FUN_00442580(const char *source, unsigned __int64 id)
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
FeslUnknown_0041E270 *FeslUnknown_00442710::FUN_00442710(__int64 id)
{
    FeslUnknown_0041E270 *result = 0;
    if (id <= 0)
        return result;
    FeslUnknown_00422490 *node = entries.head;
    while (node && !result)
    {
        FeslUnknown_0041E270 *entry = 0;
        if (node)
        {
            entry = static_cast<FeslUnknown_0041E270 *>(node->GetValue());
            node = node->next;
        }
        if (entry->GetUnk88() == static_cast<unsigned __int64>(id))
            result = entry;
    }
    return result;
}

// FUNCTION: 0x00442770
FeslUnknown_0041E270 *FeslUnknown_00442710::FUN_00442770(const char *name)
{
    FeslUnknown_0041E270 *result = 0;
    if (!name || !*name)
        return 0;
    FeslUnknown_00422490 *node = entries.head;
    if (node)
    {
        FeslUnknown_00422490 *current = node;
        while (current && !result)
        {
            FeslUnknown_0041E270 *entry = 0;
            if (current)
            {
                entry = static_cast<FeslUnknown_0041E270 *>(current->GetValue());
                current = current->next;
            }
            if (strcmp(entry->GetUnk04(), name) == 0)
                result = entry;
        }
    }
    return result;
}

// FUNCTION: 0x00442810
FeslUnknown_0041E270 *FeslUnknown_00442710::FUN_00442810(const unsigned *key)
{
    FeslUnknown_0041E270 *result = 0;
    if (!key)
        return 0;
    FeslUnknown_00422490 *node = entries.head;
    while (node && !result)
    {
        FeslUnknown_0041E270 *entry = 0;
        if (node)
        {
            entry = static_cast<FeslUnknown_0041E270 *>(node->GetValue());
            node = node->next;
        }
        unsigned words[2];
        entry->FUN_00420B40(words);
        if ((words[1] | words[0]) && words[0] == key[0] && words[1] == key[1])
            result = entry;
    }
    return result;
}

// VC8 emits these member deleting destructors when it constructs the manager.
// FUNCTION: 0x00433920 Fesl::FeslUnknown_00433210::`scalar deleting destructor'
// FUNCTION: 0x00442A50 Fesl::FeslUnknown_004425C0::`scalar deleting destructor'
// FUNCTION: 0x00442BF0 Fesl::FeslUnknown_00442B40::`scalar deleting destructor'

// Initializes the entry and callback pools with their respective growth counts.
// FUNCTION: 0x004430B0
FeslUnknown_00442710::FeslUnknown_00442710(ServiceHubImpl *)
{
    FeslUnknown_004425C0 *__restrict entryPool = &entries;
    FeslUnknown_00442B40 *__restrict callbackPool = &callbacks;
    entryPool->FUN_004428E0();
    entryPool->unk04 = false;
    entryPool->unk05 = false;
    entryPool->growth = 10;
    entryPool->freeHead = entryPool->FUN_00442A80(10);
    entryPool->freeCount = 10;
    callbackPool->FUN_004428E0();
    callbackPool->unk04 = false;
    callbackPool->unk05 = false;
    callbackPool->growth = 5;
    callbackPool->freeHead = callbackPool->FUN_00442B40(5);
    callbackPool->freeCount = 5;
    unk30 = 0;
    unk34[0] = 0;
    unkB8 = 0;
}

// Clears both pools before their destructors run.
// FUNCTION: 0x00443210
FeslUnknown_00442710::~FeslUnknown_00442710()
{
    FeslUnknown_00442B40 *__restrict callbackPool = &callbacks;
    callbackPool->FUN_004428E0();
    FeslUnknown_00442A80 *__restrict entryPool = &entries;
    entryPool->FUN_004428E0();
    unk30 = 0;
}

// FUNCTION: 0x004431A0
void *FeslUnknown_00442710::FUN_004431A0()
{
    return unk30;
}

// FUNCTION: 0x004431B0
void FeslUnknown_00442710::vf38(int a, int b, int c)
{
    vf34(a, b, 0, c);
}

// FUNCTION: 0x004431D0
void FeslUnknown_00442710::vf40(int a, int b, int c)
{
    vf3C(a, b, 0, c);
}

// FUNCTION: 0x004431F0
char *FeslUnknown_00442710::FUN_004431F0()
{
    return unk34;
}

// FUNCTION: 0x00443200
__int64 FeslUnknown_00442710::vf30()
{
    return unkB8;
}

} // namespace Fesl

// FUNCTION: 0x00443550
Fesl::FeslUnknown_00442710 *FUN_00443550(ServiceHubImpl *hub)
{
    void *memory = FUN_0041E210(sizeof(Fesl::FeslUnknown_00442710));
    if (memory)
        return new (memory) Fesl::FeslUnknown_00442710(hub);
    return 0;
}

namespace Fesl
{

// FUNCTION: 0x00443790
void FeslUnknown_00442710::vf10(FeslUnknown_004424B0 *value, FeslUnknown_0041E270 *entry)
{
    if (value->unk10 >= 0x10000)
        FUN_004432C0(value, entry);
}

// FUNCTION: 0x004437C0
void FeslUnknown_00442710::FUN_004437C0(FeslUnknown_004424B0 *value, __int64 id, const char *name)
{
    FUN_00443630(value, id, name);
    _ReadWriteBarrier();
}

// Searches the user list for a matching user and key.
// FUNCTION: 0x004437E0
bool FeslUnknown_00442710::vf14(const FeslUnknown_004424B0 *key, const FeslUnknown_0041E270 *user)
{
    if (user && key)
    {
        FeslUnknown_004422B0 visited((FeslUnknown_0041CE70("EASTL set")));
        FeslUnknown_00422490 *node = entries.head;
        while (node)
        {
            FeslUnknown_00443450 *entry = 0;
            if (node)
            {
                entry = static_cast<FeslUnknown_00443450 *>(node->GetValue());
                node = node->next;
            }
            if (user == &entry->user)
            {
                FeslUnknown_00442250 keys(entry->keys);
                FeslUnknown_00442250::Iterator found = keys.FUN_00442250(*key);
                if (found.node != keys.EndNode())
                    return true;
            }
        }
    }
    return false;
}

// Delivers the resolved users to the callback registered for this response.
// FUNCTION: 0x004438B0
void FeslUnknown_00442710::FUN_004438B0(FeslUnknown_0041F960 *response, int)
{
    FeslUnknown_00421D00 list;
    list.FUN_00421D00(response);
    unsigned count = list.GetCount();
    FeslUnknown_0041E270 **users = 0;
    unsigned used = 0;
    if (!response->HasError() && count > 0)
    {
        users =
            static_cast<FeslUnknown_0041E270 **>(Allocator::GetInstance()->vf07_Allocate(count * sizeof(*users), 2));
        for (unsigned i = 0; i < count; ++i)
        {
            FeslUnknown_0041CC90 info;
            if (list.FUN_00425C60(i, &info))
            {
                FeslUnknown_0041E270 *user = FUN_00442710(info.userId);
                if (!user)
                {
                    FeslUnknown_004424B0 key(7, 0);
                    user = FUN_00443630(&key, info.userId, info.name);
                    static_cast<FeslUnknown_00420B10 *>(user)->FUN_00420B10(
                        static_cast<int>(info.masterUserId),
                        static_cast<int>(static_cast<unsigned __int64>(info.masterUserId) >> 32));
                }
                if (user)
                    users[used++] = user;
            }
        }
    }
    FeslUnknown_00422490 *node = callbacks.head;
    unsigned id = response->GetUnk24();
    while (node)
    {
        typedef FeslUnknown_00442940::Callback Callback;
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
                callbacks.FUN_004425C0(callback, true);
            }
            break;
        }
        node = node->next;
    }
    if (users)
        Allocator::GetInstance()->vf08_Free(users, 2);
}

// FUNCTION: 0x00443AC0
FeslUnknown_0041E270 *FeslUnknown_00442710::vf0C(FeslUnknown_004424B0 *value, __int64 id, const char *name)
{
    if (value->unk10 >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

// FUNCTION: 0x00443B00
FeslUnknown_0041E270 *FeslUnknown_00442710::vf08(FeslUnknown_004424B0 *value, __int64 id, const char *name,
                                                 __int64 unused)
{
    if (value->unk10 >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

// FUNCTION: 0x00443B40
FeslUnknown_0041E270 *FeslUnknown_00442710::vf04(FeslUnknown_004424B0 *value, __int64 id, const char *name,
                                                 float unused)
{
    if (value->unk10 >= 0x10000)
        return FUN_00443630(value, id, name);
    return 0;
}

} // namespace Fesl
