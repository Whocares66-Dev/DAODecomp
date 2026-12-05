// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
// The connection states' requests: each binds its reply handler through a general (two-word) member pointer.
#include "Fesl/ConnectionState13.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/AccountService.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/NameRequest.h"
#include "Fesl/NameActivation.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <stddef.h>
#include "Fesl/FeslDateTime.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/TextList.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/ConnectionState7.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/ConnectionState10.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/ErrorContainerReader.h"
#include "Fesl/ConnectionState11.h"
#include "Fesl/ConnectionState15.h"
#include "Fesl/ConnectionState14.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/ConnectionState8.h"
#include "Fesl/AchievementDefinition.h"
#include "Fesl/ConnectionState9.h"
#include "Fesl/NameListReader.h"
#include "Fesl/ListenerSlot.h"
#include <EASTL/string.h>

using namespace Fesl;

template <> __forceinline eastl::vector<eastl::string *>::vector() : base_type()
{
}
template <> void TextStore::Strings::reserve(TextStore::Strings::size_type);
extern template void ListenerList::Notify3<ConnectionListener, int, int, int>(void (ConnectionListener::*)(int, int,
                                                                                                           int),
                                                                              int, int, int);

int FUN_0041E7E0(int, int, int);

// Processes a response and dispatches the resulting list or error.
// FUNCTION: 0x004365F0
void ConnectionState13::FUN_004365F0(TxnPacket *input, int unused)
{
    pendingRequestId = 0;
    if (!input->GetStatus())
    {
        NameListReader context;
        context.Init(input);
        TextList *owner = static_cast<ConnectionStateMachine *>(dispatcher)->session->list04;
        owner->Clear();
        if (!owner->strings)
        {
            TextStore::Strings *p = static_cast<TextStore::Strings *>(
                Allocator::GetInstance()->vf07_Allocate(sizeof(TextStore::Strings), 0));
            owner->strings = p;
            if (p)
                new (p) TextStore::Strings();
        }
        owner->strings->reserve(4);
        int bufferStorage[64];
        char *buffer = (char *)bufferStorage;
        while (context.ReadNext(buffer, 256))
        {
            eastl::string value(buffer);
            owner->Append(&value);
        }
        static_cast<ConnectionStateMachine *>(dispatcher)
            ->GetListeners()
            ->Notify2((ListenerList::Callback2)ListenerSlot(&ConnectionListener::OnPersonaNameSuggested), (int)owner,
                      (int)record);
    }
    else
    {
        ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
        unsigned result = input->GetStatus();
        if (result == 0xa0 || result == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, result);
        machine->GetListeners()->Notify3(&ConnectionListener::OnLoginFailed, (int)result, 0, 0);
    }
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

#define DEFINE_EXACT_SEND_REQUEST(ReceiverType)                                                                        \
    template <>                                                                                                        \
    inline __declspec(noinline) void TransactorImpl::SendRequest<ReceiverType>(                                        \
        Fesl::TxnPacket * request, ReceiverType * receiver, void(ReceiverType::*method)(Fesl::TxnPacket *, int),       \
        int flags, int timeout)                                                                                        \
    {                                                                                                                  \
        Fesl::MemberCallback callback;                                                                                 \
        callback.receiver = receiver;                                                                                  \
        memset(callback.storage.words, 0, sizeof(callback.storage.words));                                             \
        unsigned words[4];                                                                                             \
        memcpy(words, &method, sizeof(method));                                                                        \
        words[2] = callback.storage.words[2];                                                                          \
        words[3] = callback.storage.words[3];                                                                          \
        callback.dispatch = Fesl::FUN_00431FA0;                                                                        \
        memcpy(callback.storage.words, words, sizeof(words));                                                          \
        SendWithCallback(request, callback, (void *)flags, timeout);                                                   \
    }

DEFINE_EXACT_SEND_REQUEST(Fesl::ConnectionState7)
DEFINE_EXACT_SEND_REQUEST(Fesl::ConnectionState11)
DEFINE_EXACT_SEND_REQUEST(Fesl::ConnectionState12)
DEFINE_EXACT_SEND_REQUEST(Fesl::ConnectionState13)
#undef DEFINE_EXACT_SEND_REQUEST

namespace Fesl
{

// From src/ThirdParty_Fesl/0x00435360_FUN_00435360.cpp
// FUNCTION: 0x00435360
void Fesl::ConnectionState7::FUN_00435360(const char *nuid, const char *password, const char *info, char encrypted,
                                          const char *tos)
{
    if (!pendingRequestId)
    {
        char buffer[0x400];
        TxnPacket request(buffer, 0x400);
        bool hasText = false;
        if (info)
        {
            hasText = *info != 0;
            _ReadWriteBarrier();
        }
        if (info && hasText)
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
                ->vf48(&request, 0, 0, encrypted, info, tos);
        else
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
                ->vf48(&request, nuid, password, encrypted, 0, tos);
        void (ConnectionState7::*method)(TxnPacket *, int) = &ConnectionState7::FUN_004341F0;
        int zero = 0;
        AccountService *account =
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->GetService0());
        account->vf00()->SendRequest(&request, this, method, zero, 20000);
        pendingRequestId = request.GetUnk24();
        data = LoginCredentials(nuid, password, info, encrypted);
    }
}

// From src/ThirdParty_Fesl/0x00435560_FUN_00435560.cpp
// Requests the text for a country code.
// FUNCTION: 0x00435560
void ConnectionState10::FUN_00435560(const char *code)
{
    TxnPacket request;
    if (code && !*code)
        code = 0;
    static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
        ->vf1C(&request, const_cast<char *>(code));
    void (ConnectionState10::*method)(TxnPacket *, int) = &ConnectionState10::FUN_00434530;
    TransactorImpl *transactor =
        static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])->vf00();
    transactor->SendWithCallback(&request, MemberCallback(this, method), 0, 30000);
}

// From src/ThirdParty_Fesl/0x00435730_FUN_00435730.cpp
// Copies a record and submits a request with a callback.
// FUNCTION: 0x00435730
void ConnectionState12::FUN_00435730(const NameRequest *source)
{
    char buffer[128];
    TxnPacket request(buffer, 128);
    NameRequest *allocated =
        static_cast<NameRequest *>(Allocator::GetInstance()->vf07_Allocate(sizeof(NameRequest), 0));
    record = allocated;
    if (allocated)
        new (allocated) NameRequest;
    record->CopyFrom(source);
    static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
        ->vf54(&request, const_cast<char *>(source->name));
    void (ConnectionState12::*method)(TxnPacket *, int) = &ConnectionState12::FUN_00434880;
    AccountService *account =
        static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->GetService0());
    TransactorImpl *transactor = account->vf00();
    transactor->SendWithCallback(&request, MemberCallback(this, method), 0, 10000);
    recordTransaction = request.GetUnk24();
}

// From src/ThirdParty_Fesl/0x00435840_FUN_00435840.cpp
// FUNCTION: 0x00435840
void Fesl::ConnectionState12::FUN_00435840(const char *text)
{
    if (!nameTransaction)
    {
        char *dest = name;
        if (!text)
            *dest = 0;
        else
            strncpy(dest, text, 64);
        char buffer[256];
        TxnPacket request(buffer, 256);
        static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
            ->vf4C(&request, text);
        void (ConnectionState12::*method)(TxnPacket *, int) = &ConnectionState12::FUN_00434950;
        int zero = 0;
        AccountService *account =
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->GetService0());
        account->vf00()->SendRequest(&request, this, method, zero, 10000);
        nameTransaction = request.GetUnk24();
    }
}

// From src/ThirdParty_Fesl/0x004358F0_FUN_004358F0.cpp
// Initializes request fields, dispatches the request, and saves its handle.
// FUNCTION: 0x004358F0
void ConnectionState12::vf48(char *value)
{
    if (valueTransaction == 0)
    {
        char buffer[0x100];
        TxnPacket request(buffer, 0x100);
        static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
            ->vf58(&request, value);
        void (ConnectionState12::*method)(TxnPacket *, int) = &ConnectionState12::FUN_00434A70;
        int zero = 0;
        AccountService *account =
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->GetService0());
        account->vf00()->SendRequest(&request, this, method, zero, 10000);
        valueTransaction = request.GetUnk24();
    }
}

// Starts a Fesl request for the supplied input.
// FUNCTION: 0x00436020
void ConnectionState11::FUN_00436020(const AccountInfo *account, char flag)
{
    if (!pendingRequestId)
    {
        TxnPacket request;
        flag1A = flag;
        if (account != static_cast<ConnectionStateMachine *>(dispatcher)->session->account)
            *static_cast<ConnectionStateMachine *>(dispatcher)->session->account = *account;
        FeslDate dob(account->birthDate);
        AccountService *service =
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0]);
        service->vf50(&request, account->name, account->password, *reinterpret_cast<const bool *>(&account->flag33C),
                      *reinterpret_cast<const bool *>(&account->flag33D), account->textA0, &dob, 0, 0, 1, 0, 0, 0, 0,
                      account->text128, account->country, account->language,
                      static_cast<ConnectionStateMachine *>(dispatcher)->tosVersion[0]
                          ? static_cast<ConnectionStateMachine *>(dispatcher)->tosVersion
                          : 0);
        void (ConnectionState11::*method)(TxnPacket *, int) = &ConnectionState11::FUN_00435620;
        int zero = 0;
        AccountService *accountService =
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0]);
        accountService->vf00()->SendRequest(&request, this, method, zero, 20000);
        pendingRequestId = request.GetUnk24();
    }
}

// From src/ThirdParty_Fesl/0x004362D0_FUN_004362D0.cpp
// Initializes a request and submits it to the service with a callback.
// FUNCTION: 0x004362D0
void ConnectionState9::FUN_004362D0()
{
    TxnPacket request;
    static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])->vf5C(&request);
    void (ConnectionState9::*method)(TxnPacket *, int) = &ConnectionState9::FUN_00435EC0;
    AccountService *account =
        static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->GetService0());
    TransactorImpl *transactor = account->vf00();
    transactor->SendWithCallback(&request, MemberCallback(this, method), 0, 10000);
}

// From src/ThirdParty_Fesl/0x00436840_FUN_00436840.cpp
// Starts the login the activation asks for.
// FUNCTION: 0x00436840
void ConnectionState12::OnActivate(const void *value)
{
    int zero = 0;
    const Activation *input = static_cast<const Activation *>(value);
    const Activation *p = input ? (input->type == 6 ? input : 0) : 0;
    int kind = p ? p->kind : zero;
    name[0] = zero;
    switch (kind)
    {
    case 0: {
        char buffer[128];
        TxnPacket fields(buffer, 128);
        static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
            ->vf64(&fields);
        void (ConnectionState12::*method)(TxnPacket *, int) = &ConnectionState12::FUN_00436410;
        AccountService *account =
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->GetService0());
        account->vf00()->SendRequest(&fields, this, method, zero, 10000);
        break;
    }
    case 1:
        FUN_00435730(&p->record);
        break;
    case 2:
        FUN_00435840(p->name);
        break;
    }
}

// FUNCTION: 0x00436920
void ConnectionState13::OnActivate(const void *value)
{
    const NameActivation *activation = static_cast<const NameActivation *>(value);
    const NameRequest *source = &(activation ? (activation->type == 7 ? activation : 0) : 0)->record;
    record = static_cast<NameRequest *>(Allocator::GetInstance()->vf07_Allocate(sizeof(NameRequest), 0));
    if (record)
        new (record) NameRequest;
    record->CopyFrom(source);
    char buffer[0x400];
    TxnPacket request(buffer, sizeof(buffer));
    static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
        ->vf60(&request, source->name, const_cast<const char **>(source->strings), source->stringCount, 4);
    void (ConnectionState13::*method)(TxnPacket *, int) = &ConnectionState13::FUN_004365F0;
    AccountService *account =
        static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->GetService0());
    TransactorImpl *transactor = account->vf00();
    transactor->SendWithCallback(&request, MemberCallback(this, method), 0, 10000);
    pendingRequestId = request.GetUnk24();
}

} // namespace Fesl
