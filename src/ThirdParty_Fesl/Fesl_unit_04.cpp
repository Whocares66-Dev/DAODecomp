// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AccountService.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00421FB0.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/ListenerList.h"
#include <EASTL/allocator.h>
#include <stdio.h>
struct FeslU04Entry;
extern const char *DAT_00BF1AC0;
int FUN_0041E160(unsigned);

#include <string.h>
#include <new>
__forceinline Fesl::AchievementGrant::AchievementGrant()
{
    key[0] = 0;
    name[0] = 0;
    count = 0;
}
int FUN_0041E7B0(int, int, const char *);
// Reads achievements and dispatches the completion callback.
// From src/ThirdParty_Fesl/0x0043B9A0_FUN_0043B9A0.cpp
// FUNCTION: 0x0043B9A0
void Fesl::AchievementManagerImpl::FUN_0043B9A0(Fesl::TxnPacket *input, int unused)
{
    if (!input->HasError())
    {
        Fesl::NextChunkReader it(input);
        Fesl::AchievementDefinitionRecord a;
        if (it.ReadNextDefinition(&a))
        {
            do
            {
                Fesl::AchievementGrant d;
                strncpy(d.key, a.group, 32);
                strncpy(d.name, a.name, 32);
                d.count = a.count;
                d.owner = a.owner;
                d.date = a.date;
                ownedGrants.values.push_back(d);
            } while (it.ReadNextDefinition(&a));
        }
        if (!ownedGrants.Count())
            FUN_0041E7B0(0x41434849, 0x45564e5a, 0);
        Fesl::AchievementManagerImpl *svc = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int result = svc->TranslateError(0);
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            result);
    }
    else
    {
        unsigned code = input->GetStatus();
        Fesl::AchievementManagerImpl *svc = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int result = svc->TranslateError(code);
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            result);
    }
}

typedef __int64 Pair;
struct FeslU04Entry
{
    int key, unk;
    Pair pair;
};
ServiceHubImpl *FUN_0041E250();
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
