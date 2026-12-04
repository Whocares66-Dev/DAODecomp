// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DEASTL_USER_DEFINED_ALLOCATOR
#include <string.h>
#include <intrin.h>
#include <stddef.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/TextList.h"
#include <new>

// The out-of-line reserve body (0x00434E40, shared by the FESL pointer vectors).
template <> void Fesl::TextStore::Strings::reserve(Fesl::TextStore::Strings::size_type);

#include "Fesl/ConnectionListener.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AccountService.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/ConnectionState7.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/ConnectionSession.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

int FUN_0041E7E0(int, int, int);

using Fesl::ConnectionListener;
using Fesl::ConnectionStateMachine;
using Fesl::ListenerList;

// The listener dispatch resolves to the folded out-of-line body 0x00438090.
extern template void ListenerList::Notify1<ConnectionListener>(void (ConnectionListener::*)(int), int);

// Defined before the pragma below: ConnectionListener callbacks keep the one-word form, while the
// handler callbacks after it use two words.
static __forceinline void NotifyLoginError(ConnectionStateMachine *owner, int code)
{
    (owner->overrideListeners ? owner->overrideListeners : &owner->listeners)
        ->Notify1(&ConnectionListener::OnLoginError, code);
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

// From src/ThirdParty_Fesl/0x00434950_FUN_00434950.cpp
// FUNCTION: 0x00434950
void Fesl::ConnectionState12::FUN_00434950(TxnPacket *response, int unused)
{
    nameTransaction = 0;
    unsigned error = response->GetStatus();
    if (!error)
    {
        struct Local
        {
            TxnPacket *response;
            int buf[32];
            __int64 id;
        } local;
        local.response = response;
        response->GetString("lkey", reinterpret_cast<char *>(local.buf), 128);
        local.id = local.response->GetNumber64("userId", 0);
        char *src = name;
        char *dst = static_cast<ConnectionStateMachine *>(dispatcher)->session->name86C;
        if (!src)
            *dst = 0;
        else
            strncpy(dst, src, 64);
        static_cast<ConnectionStateMachine *>(dispatcher)->SetAccountSession((char *)local.buf, src, local.id);
        dispatcher->EnterState(14, 0);
    }
    else if (!FUN_00433F20(response->GetStatus()))
    {
        ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        if (error == 0xa0 || error == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, error);
        NotifyLoginError(owner, error);
    }
}

// From src/ThirdParty_Fesl/0x00436160_FUN_00436160.cpp
// FUNCTION: 0x00436160
void Fesl::TextStore::Reserve(int count)
{
    Clear();
    if (!strings)
    {
        strings = (Strings *)Fesl::Allocator::GetInstance()->vf07_Allocate(sizeof(Strings), 0);
        Strings *p = strings;
        if (p)
            new (p) Strings;
    }
    if (count > 0)
        strings->reserve(count);
}

// From src/ThirdParty_Fesl/0x00436DE0_FUN_00436DE0.cpp
// Reads a length prefix (0x00436C50) for the text readers.
static __forceinline unsigned ReadLength(Fesl::TagArchive *archive)
{
    int length = 0;
    archive->ReadTaggedInt32(&length);
    return length;
}

// FUNCTION: 0x00436DE0
void Fesl::TagArchive::ReadString(char *out, int size)
{
    unsigned length = ReadLength(this);
    ByteStream *source = stream;
    if (source->position + length > source->capacity)
    {
        source->error = -1004;
        return;
    }
    unsigned count = length;
    if (length > 0)
    {
        source->ReadBytes(out, length);
    }
    if ((int)count >= size)
    {
        count = size;
    }
    out[count] = 0;
}

// From src/ThirdParty_Fesl/0x00437920_FUN_00437920.cpp
// FUNCTION: 0x00437920
Fesl::AchievementHistoryEntry::AchievementHistoryEntry(const AchievementHistoryEntry &other)
    : owner(other.owner), from(other.from), to(other.to), count(other.count)
{
    memcpy(name, other.name, 32);
    memcpy(group, other.group, 32);
}

// From src/ThirdParty_Fesl/0x004379D0_FUN_004379D0.cpp
// FUNCTION: 0x004379D0
Fesl::AchievementHistoryEntry &Fesl::AchievementHistoryEntry::operator=(const AchievementHistoryEntry &other)
{
    AchievementHistoryEntry *self = this;
    owner = other.owner;
    from = other.from;
    to = other.to;
    count = other.count;
    for (int i = 0; i != 32; ++i)
        name[i] = other.name[i];
    for (int j = 0; j != 32; ++j)
        group[j] = other.group[j];
    return *self;
}

namespace Fesl
{
extern int(__cdecl *PTR_FUN_00BF1E0C)(const AchievementHistoryEntry *, const AchievementHistoryEntry *);
extern int(__cdecl *DAT_00BF1E10)(const AwardHistoryRecord *, const AwardHistoryRecord *);

// The by-value sort adaptors: they order two history entries by the comparator the sort installed.
// From src/ThirdParty_Fesl/0x00437BB0_FUN_00437BB0.cpp
// FUNCTION: 0x00437BB0
bool __cdecl FUN_00437BB0(AchievementHistoryEntry a, AchievementHistoryEntry b)
{
    return PTR_FUN_00BF1E0C(&a, &b) < 0;
}

// From src/ThirdParty_Fesl/0x00437BD0_FUN_00437BD0.cpp
// FUNCTION: 0x00437BD0
bool __cdecl FUN_00437BD0(AwardHistoryRecord a, AwardHistoryRecord b)
{
    return DAT_00BF1E10(&a, &b) < 0;
}
} // namespace Fesl

// From src/ThirdParty_Fesl/0x00437BF0_FUN_00437BF0.cpp
// FUNCTION: 0x00437BF0
Fesl::AchievementDefinitionEntry *Fesl::AchievementGroupEntry::GetEntryByIndex(int index)
{
    eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator it = entries.begin();
    eastl::vector_map<eastl::string, AchievementDefinitionEntry>::iterator end = entries.end();
    while (it != end)
    {
        AchievementDefinitionEntry *result = &it->second;
        if (it->second.awardIndex == index)
            return result;
        ++it;
    }
    return 0;
}
