// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <string.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AccountService.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/ConnectionState8.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/FeslUnknown_00434E40.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/AchievementDefinition.h"
#include "Fesl/TextList.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/string.h>
#include <new>

// Defined before the pragma below: ConnectionListener callbacks keep the one-word form, while the
// handler callbacks after it use two words.
static __forceinline void NotifyAuthFailed(Fesl::ConnectionStateMachine *owner, int code)
{
    (owner->overrideListeners ? owner->overrideListeners : &owner->listeners)
        ->Notify3(&Fesl::ConnectionListener::OnAuthFailed, code, 0, 0);
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

using namespace Fesl;

template <> eastl::string &eastl::string::assign(const char *, const char *);

// Match 0x00433700 (88B) for the ConnectionState8 specialization.
template <>
inline __declspec(noinline) void TransactorImpl::SendRequest<ConnectionState8>(
    TxnPacket *request, ConnectionState8 *receiver, void (ConnectionState8::*method)(TxnPacket *, int), int flags,
    int timeout)
{
    MemberCallback callback;
    callback.receiver = receiver;
    memset(callback.storage.words, 0, sizeof(callback.storage.words));
    unsigned words[4];
    memcpy(words, &method, sizeof(method));
    words[2] = callback.storage.words[2];
    words[3] = callback.storage.words[3];
    callback.dispatch = FUN_00431FA0;
    memcpy(callback.storage.words, words, sizeof(words));
    SendWithCallback(request, callback, (void *)flags, timeout);
}

// From src/ThirdParty_Fesl/0x00435480_FUN_00435480.cpp
// Builds and schedules a request, or reports a missing argument.
// FUNCTION: 0x00435480
void ConnectionState8::vf3C(const char *value)
{
    if (value)
    {
        TxnPacket request;
        if (data.textA4[0])
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
                ->vf90(&request, 0, 0, data.textA4, value, 0);
        else
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
                ->vf90(&request, data.text04, data.text84, 0, value, 0);
        void (ConnectionState8::*method)(TxnPacket *, int) = &ConnectionState8::FUN_00434480;
        int zero = 0;
        AccountService *account =
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->GetService0());
        account->vf00()->SendRequest(&request, this, method, zero, 10000);
    }
    else
    {
        NotifyAuthFailed(static_cast<ConnectionStateMachine *>(dispatcher), 0x15);
    }
}

// From src/ThirdParty_Fesl/0x004361C0_FUN_004361C0.cpp
// Copies a string into a newly allocated entry and appends it to the list.
// FUNCTION: 0x004361C0
void TextStore::Append(const eastl::string *source)
{
    if (!strings)
    {
        Clear();
        if (!strings)
        {
            TextStore::Strings *newList =
                static_cast<TextStore::Strings *>(Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0));
            strings = newList;
            if (newList)
            {
                newList->mpBegin = 0;
                newList->mpEnd = 0;
                newList->mpCapacity = 0;
                newList->mAllocator.eastl::allocator::allocator("EASTL vector");
            }
        }
    }
    eastl::string *entry = static_cast<eastl::string *>(Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0));
    if (entry)
        entry = new (entry) eastl::string();
    if (source != entry)
        entry->assign(source->begin(), source->end());
    strings->push_back(entry);
}

// From src/ThirdParty_Fesl/0x00436AA0_FUN_00436AA0.cpp
// Writes a 16-bit value to the stream.
// FUNCTION: 0x00436AA0
void TagArchive::WriteUInt16(unsigned short value)
{
    stream->Write(value, 2);
}

// From src/ThirdParty_Fesl/0x00437540_FUN_00437540.cpp
// FUNCTION: 0x00437540
void AchievementDefinition::SetName(const char *source)
{
    if (source == 0)
    {
        name[0] = 0;
        return;
    }
    strncpy(name, source, sizeof(name));
}

// From src/ThirdParty_Fesl/0x00437A50_FUN_00437A50.cpp
// Copies the owner, the date and time, the count and both names.
// FUNCTION: 0x00437A50
AwardHistoryRecord::AwardHistoryRecord(const AwardHistoryRecord &src)
    : owner(src.owner), date(src.date), count(src.count)
{
    memcpy(name, src.name, sizeof(name));
    memcpy(group, src.group, sizeof(group));
}
