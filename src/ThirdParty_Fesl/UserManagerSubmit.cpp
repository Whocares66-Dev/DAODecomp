// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AccountService.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/UserManagerImpl.h"
#include "ServiceHubImpl.h"
#include <new>

struct FeslU04Entry
{
    int key, unk;
    __int64 pair;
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
