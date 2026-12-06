// The original translation unit of the object 0x00431160..0x00436A50 (Fesl connection manager), functions in exe
// order (dev/translation-units.md section 6: one of the library's own objects, after the core object).

// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <EASTL/fixed_vector.h>
#include <EASTL/string.h>

template <> inline void eastl::basic_string<char, eastl::allocator>::DoFree(value_type *p, size_type n)
{
    if (p)
        mAllocator.deallocate(p, n * sizeof(value_type));
}

template <> inline void eastl::basic_string<char, eastl::allocator>::DeallocateSelf()
{
    if ((mpCapacity - mpBegin) > 1)
        DoFree(mpBegin, (size_type)(mpCapacity - mpBegin));
}

template <> inline eastl::basic_string<char, eastl::allocator>::~basic_string()
{
    DeallocateSelf();
}

#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/ConnectionListener.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/CountryRecord.h"
#include "Fesl/CountryTableInterface.h"
#include "Fesl/TxnService.h"
#include "Fesl/LoginCredentials.h"
#include "Fesl/LoginReply.h"
#include "Fesl/SessionNames.h"
#include "Fesl/NameRequest.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryTable.h"
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/TextList.h"
#include "Fesl/ConnectionSession.h"

template <>
inline eastl::VectorBase<Fesl::CountryTableInterface::Entry *, eastl::allocator>::VectorBase()
    : mpBegin(0), mpEnd(0), mpCapacity(0), mAllocator(EASTL_VECTOR_DEFAULT_NAME)
{
}

template <> inline Fesl::CountryStore::Entries::base_type::~VectorBase()
{
    if (mpBegin)
        mAllocator.deallocate(mpBegin, (mpCapacity - mpBegin) * sizeof(Fesl::CountryStore::Entries::value_type));
}

template <> inline eastl::vector<Fesl::CountryTableInterface::Entry *, eastl::allocator>::vector() : base_type()
{
}

template <> inline Fesl::CountryStore::Entries::~vector()
{
}

template <> inline Fesl::TextStore::Strings::base_type::~VectorBase()
{
    if (mpBegin)
        mAllocator.deallocate(mpBegin, (mpCapacity - mpBegin) * sizeof(Fesl::TextStore::Strings::value_type));
}

template <> inline Fesl::TextStore::Strings::~vector()
{
}
#include "Fesl/TitleParametersImpl.h"
#include "DirtySDK/NetConn.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/SystemService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/StateHandler.h"

__forceinline Fesl::StateHandler::~StateHandler()
{
}

#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/CountryActivation.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/CoreServicesRegistration.h"
#include "Fesl/ChunkService.h"
#include "Fesl/AccountService.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "Fesl/NameActivation.h"
#include "Fesl/AccountInfo.h"
#include <time.h>
#include "Fesl/Debug.h"
#include "Fesl/ConnectionState0.h"
#include "Fesl/ConnectionState1.h"
#include "Fesl/ConnectionState2.h"
#include "Fesl/ConnectionState4.h"
#include "Fesl/ConnectionState5.h"
#include "Fesl/ConnectionState6.h"
#include "Fesl/ConnectionState7.h"
#include "Fesl/ConnectionState8.h"
#include "Fesl/ConnectionState9.h"
#include "Fesl/ConnectionState10.h"
#include "Fesl/ConnectionState11.h"
#include "Fesl/ConnectionState14.h"
#include "Fesl/ConnectionState15.h"
#include "Fesl/ConnectionState16.h"
#include "Fesl/ConnectionState17.h"
#include "Fesl/ConnectionState18.h"
#include "Fesl/ConnectionState3.h"
#include "Fesl/ConnectionState13.h"
#include "Fesl/ConnectionState12.h"

Fesl::ConnectionManagerImpl *DAT_00C1DA20 = 0;

__int64 FUN_00420D40();

using namespace Fesl;

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;

extern Fesl::FeslTransactionTransport DAT_00BF1DDC;

Fesl::HostResolverImpl *FUN_00428400(ServiceHubImpl *hub); // 0x00428400

Fesl::AriesConnection *FUN_00426D60(int size); // 0x00426D60

Fesl::AccountService *FUN_0042B8B0(ServiceHubImpl *hub); // 0x0042B8B0

Fesl::UserManagerImpl *FUN_00443550(ServiceHubImpl *hub); // 0x00443550

void FUN_0042EBD0(); // 0x0042EBD0: idles the FESL services

#pragma inline_depth(0)
#include "Fesl/FeslUnknown_004424B0.h"
#pragma inline_depth()
#include "Fesl/CountryListReader.h"
#include "Fesl/FeslUnknown_00434E40.h"
#include "Fesl/NameListReader.h"
#include "Fesl/PersonaListReader.h"
#include <EASTL/internal/hashtable.h>
#include "Fesl/LoginActivation.h"
#include "Fesl/FrameworkParametersImpl.h"
#include "DirtySDK/Socket.h"
#include "Fesl/StateMachine.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/ErrorContainerReader.h"
#include "Fesl/ListenerList.h"
#include <intrin.h>
#include "ErrorQueue.h"
#include "Fesl/MemberCallback.h"

struct FeslEvent
{
    int type;
    int createFlags;
    char send;
    char flag9;
};

// The activation record 0x00433B10 passes to handler 0x12 (the error state).
struct ErrorStateActivation
{
    int a, b, c, d;
    char e;
};

int FUN_0041E7E0(int, int, int);

struct AccountErrorField
{
    char *name;
    int value;
};

// ErrorQueue::FUN_00420FF0 receives the six-word callback by value; ErrorQueue.h spells those words as six
// parameters, which share the by-value layout.
typedef bool (ErrorQueue::*QueueCallback)(int code, Fesl::MemberCallback callback, void *context);

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

// Folded with vf50 at 0x004322B0.
void ConnectionStateHandler::vf54()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->ReenterState();
}

namespace Fesl
{
typedef void (ConnectionListener::*ListenerStatus3)(int, int, int);

// The header declares the DirtySDK entry point without the (unused) parameter its callers push.

// The session settings' status, read once.
static __forceinline unsigned LoadStatus(const int *status)
{
    return *(volatile unsigned *)status;
}

static __forceinline ListenerList *ActiveListeners(ConnectionStateMachine *owner)
{
    return owner->overrideListeners ? owner->overrideListeners : &owner->listeners;
}

} // namespace Fesl

template <> eastl::string &eastl::string::assign(const char *, const char *);

// The connection states' requests: each binds its reply handler through a general (two-word) member pointer.

namespace Fesl
{
class __single_inheritance ConnectionListener;

}

#include <stddef.h>

template <> __forceinline eastl::vector<eastl::string *>::vector() : base_type()
{
}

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

// From src/ThirdParty_Fesl/0x00431160_FUN_00431160.cpp
// FUNCTION: 0x00431160 Fesl::CountryTableInterface::`scalar deleting destructor'
void EmitCountryListInterfaceDestructor(CountryTableInterface *list)
{
    list->CountryTableInterface::~CountryTableInterface();
}

// Emit the deleting destructor for the account-service interface vftable.
// FUNCTION: 0x00431180 Fesl::TxnService::`scalar deleting destructor'
void EmitAccountServiceDestructor(Fesl::TxnService *service)
{
    service->TxnService::~TxnService();
}

// From src/ThirdParty_Fesl/0x004311A0_FUN_004311A0.cpp
// FUNCTION: 0x004311A0 Fesl::ConnectionManager::`scalar deleting destructor'
void EmitConnectionInterfaceDestructor(ConnectionManager *connection)
{
    connection->ConnectionManager::~ConnectionManager();
}

// From src/ThirdParty_Fesl/0x004311F0_FUN_004311F0.cpp
// FUNCTION: 0x004311F0
LoginCredentials &LoginCredentials::operator=(const LoginCredentials &other)
{
    const char *src = other.text04;
    char *dst = text04;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x80);
    src = other.text84;
    dst = text84;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x20);
    src = other.textA4;
    dst = textA4;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    encrypted = other.encrypted;
    return *this;
}

// From src/ThirdParty_Fesl/0x00431280_FUN_00431280.cpp
// FUNCTION: 0x00431280
LoginReply::LoginReply(TxnPacket *packet)
{
    reply = packet;
    reply->GetString("lkey", lkey, 128);
    userId = reply->GetNumber64("userId", 0);
    if (!reply->GetString("encryptedLoginInfo", encryptedLoginInfo, 1024))
        encryptedLoginInfo[0] = 0;
    reply->GetString("nuid", nuid, 128);
}

// From src/ThirdParty_Fesl/0x00431300_FUN_00431300.cpp
// Copies the first 0x400 bytes and then the trailing 0x40-byte region.
// FUNCTION: 0x00431300
SessionNames &SessionNames::operator=(const SessionNames &other)
{
    if (other.text == 0)
    {
        text[0] = 0;
    }
    else
    {
        strncpy(text, other.text, 0x400);
    }

    const char *tail = other.shortText;
    char *destination = shortText;
    if (tail == 0)
    {
        *destination = 0;
        return *this;
    }

    strncpy(destination, tail, 0x40);
    return *this;
}

// FUNCTION: 0x00431350
Fesl::AccountInfo::AccountInfo()
{
    flag33C = 0;
    flag33D = 0;
    name[0] = 0;
    password[0] = 0;
    textA0[0] = 0;
    country[0] = 0;
    language[0] = 0;
    text128[0] = 0;
    text150[0] = 0;
    text183[0] = 0;
    text1B6[0] = 0;
    text236[0] = 0;
    text2B6[0] = 0;
    text2F6[0] = 0;
    accountVersion = 1;
}

// FUNCTION: 0x004313C0
Fesl::AccountInfo::AccountInfo(const char *newName, const char *newPassword, const FeslDate *newBirthDate,
                               const char *newText128, const char *newCountry, const char *newTextA0, char newFlag33C,
                               char newFlag33D)
{
    flag33C = newFlag33C;
    flag33D = newFlag33D;
    name[0] = 0;
    password[0] = 0;
    textA0[0] = 0;
    country[0] = 0;
    language[0] = 0;
    text128[0] = 0;
    if (newName)
        strncpy(name, newName, sizeof(name));
    if (newPassword)
        strncpy(password, newPassword, sizeof(password));
    if (newTextA0)
        strncpy(textA0, newTextA0, sizeof(textA0));
    if (newCountry)
        strncpy(country, newCountry, sizeof(country));
    if (newBirthDate)
        birthDate = *newBirthDate;
    if (newText128)
        strncpy(text128, newText128, sizeof(text128));
    text150[0] = 0;
    text183[0] = 0;
    text1B6[0] = 0;
    text236[0] = 0;
    text2B6[0] = 0;
    text2F6[0] = 0;
    accountVersion = 1;
}

// FUNCTION: 0x004314E0
inline Fesl::AccountInfo::~AccountInfo()
{
}

static __forceinline void CopyText(char *destination, const char *source, size_t size)
{
    if (!source)
        *destination = 0;
    else
        strncpy(destination, source, size);
}

// Copies a bounded string, or empties the field when there is none. The constructor selects each destination
// through the null test, as the original did.
static __forceinline void CopyTextIfSet(char *destination, const char *source, unsigned size)
{
    if (source)
        strncpy(destination, source, size);
    else
        *destination = 0;
}

// FUNCTION: 0x004314F0
Fesl::AccountInfo &Fesl::AccountInfo::operator=(const AccountInfo &other)
{
    CopyText(name, other.name, sizeof(name));
    CopyText(password, other.password, sizeof(password));
    CopyText(textA0, other.textA0, sizeof(textA0));
    CopyText(country, other.country, sizeof(country));
    CopyText(language, other.language, sizeof(language));
    birthDate.SetDate(other.birthDate.month, other.birthDate.day, other.birthDate.year);
    CopyText(text128, other.text128, sizeof(text128));
    flag33C = other.flag33C;
    flag33D = other.flag33D;
    CopyText(text150, other.text150, sizeof(text150));
    CopyText(text183, other.text183, sizeof(text183));
    CopyText(text1B6, other.text1B6, sizeof(text1B6));
    CopyText(text236, other.text236, sizeof(text236));
    CopyText(text2B6, other.text2B6, sizeof(text2B6));
    CopyText(text2F6, other.text2F6, sizeof(text2F6));
    accountVersion = other.accountVersion;
    return *this;
}

// FUNCTION: 0x004316E0
void Fesl::AccountInfo::SetLanguage(const char *text)
{
    CopyText(language, text, sizeof(language));
}

// From src/ThirdParty_Fesl/0x00431710_FUN_00431710.cpp
// Frees existing strings and copies up to four input strings.
// FUNCTION: 0x00431710
void NameRequest::SetStrings(const char **source, int count)
{
    NameRequest *self = this;
    int i = 0;
    int zero = i;
    if (self->stringCount > i)
    {
        for (int j = i; j < self->stringCount; ++j)
            Allocator::GetInstance()->vf08_Free(self->strings[j], zero);
        Allocator::GetInstance()->vf08_Free(self->strings, 2);
        self->strings = (char **)zero;
        self->stringCount = zero;
    }
    if (count > i)
    {
        if (count > 4)
            count = 4;
        self->strings = (char **)Allocator::GetInstance()->vf07_Allocate(count * 4, zero);
        for (; i < count; ++i)
        {
            const char *s = source[i];
            char *p;
            if (!s)
                p = 0;
            else
            {
                unsigned len = (unsigned)strlen(s);
                p = (char *)Allocator::GetInstance()->vf07_Allocate(len + 1, 0);
                strcpy(p, s);
            }
            self->strings[i] = p;
        }
        self->stringCount = count;
    }
}

__forceinline void NameRequest::CopyFrom(const NameRequest *source)
{
    if (!source)
        name[0] = 0;
    else
        strncpy(name, source->name, sizeof(name));
    flag = source->flag;
    SetStrings(const_cast<const char **>(source->strings), source->stringCount);
}

__forceinline NameRequest::NameRequest(const NameRequest *source) : strings(0), stringCount(0), flag(0)
{
    CopyFrom(source);
}

__forceinline ConnectionState12::~ConnectionState12()
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

__forceinline ConnectionState13::~ConnectionState13()
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

// From src/ThirdParty_Fesl/0x00431810_FUN_00431810.cpp
// FUNCTION: 0x00431810
unsigned ConnectionManagerImpl::vf05()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner == 0)
        return 0;
    return owner->connectionMode;
}

// From src/ThirdParty_Fesl/0x00431820_FUN_00431820.cpp
// FUNCTION: 0x00431820
int ConnectionManagerImpl::GetConnectionState() const
{
    if (dispatcher != 0)
    {
        return dispatcher->connectionState;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431830_FUN_00431830.cpp
// FUNCTION: 0x00431830
int ConnectionManagerImpl::vf03()
{
    if (dispatcher != 0)
    {
        return dispatcher->networkState;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431840_FUN_00431840.cpp
// FUNCTION: 0x00431840
char *ConnectionManagerImpl::vf26()
{
    if (dispatcher != 0)
    {
        return dispatcher->text84;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431850_FUN_00431850.cpp
// FUNCTION: 0x00431850
SessionSettings *ConnectionManagerImpl::GetSessionSettings()
{
    if (dispatcher != 0)
    {
        return &dispatcher->session->settings;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431870_FUN_00431870.cpp
// FUNCTION: 0x00431870
char *ConnectionManagerImpl::vf27()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
    {
        return owner->sessionText;
    }
    return 0;
}

// FUNCTION: 0x00431880
Fesl::FeslDateTime *Fesl::ConnectionManagerImpl::GetServerTime()
{
    __int64 now = FUN_00420D40();
    serverTime.SetFromTime64(serverTimeOffset + now);
    return &serverTime;
}

// FUNCTION: 0x004318B0
Fesl::FeslDateTime *Fesl::ConnectionManagerImpl::GetLocalServerTime()
{
    __time64_t now = _time64(0);
    tm utc = *_gmtime64(&now);
    __time64_t local = _mktime64(&utc);
    int offset = (int)_difftime64(local, now);
    __int64 result = serverTimeOffset - offset + now;
    if (utc.tm_isdst)
        result += 3600;
    localServerTime.SetFromTime64(result);
    return &localServerTime;
}

// FUNCTION: 0x00431950
void Fesl::ConnectionManagerImpl::SetServerTime(FeslDateTime *time)
{
    FeslDateTime now;
    now.SetFromTime64(FUN_00420D40());
    serverTimeOffset = time->ToTime64() - now.ToTime64();
}

// FUNCTION: 0x004319A0
void Fesl::ConnectionManagerImpl::SetServerTimeFields(int month, int day, int year, int hour, int minute, int second)
{
    FeslDateTime date;
    date.SetDateTime(month, (signed char)day, (short)year, (unsigned char)hour, (unsigned char)minute,
                     (unsigned char)second);
    serverTimeOffset = date.ToTime64() - FUN_00420D40();
}

// From src/ThirdParty_Fesl/0x00431A10_FUN_00431A10.cpp
// FUNCTION: 0x00431A10
char *ConnectionManagerImpl::vf31()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
    {
        SessionSettings *settings = &owner->session->settings;
        if (settings != 0)
            return settings->locale;
    }
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x00431A30
void Fesl::ConnectionStateMachine::SetAccountSession(const char *text, const char *name, __int64 id)
{
    char *dst = text84;
    if (!text)
        *dst = 0;
    else
        strncpy(dst, text, 0x80);
    typedef UserKey Key;
    union {
        __int64 alignment;
        unsigned words[sizeof(Key) / sizeof(unsigned)];
    } storage;
    Key *key = reinterpret_cast<Key *>(storage.words);
    key->Key::UserKey(0, 0);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    static_cast<UserManagerImpl *>(hub->GetManager5())->UpdateUserInfo(key, id, name);
    key->Key::~Key();
    _ReadWriteBarrier();
}

#pragma inline_depth()

// From src/ThirdParty_Fesl/0x00431AA0_FUN_00431AA0.cpp
// FUNCTION: 0x00431AA0
void ConnectionStateMachine::EnterState(unsigned key, const void *arg)
{
    StateMachine::EnterState(key, arg);
}

// From src/ThirdParty_Fesl/0x00431AB0_FUN_00431AB0.cpp
// FUNCTION: 0x00431AB0
void ConnectionStateMachine::ReenterState()
{
    int list[10] = {7, 8, 9, 10, 11, 12, 13, 14, 15, -1};
    for (int i = 0; list[i] != -1; i++)
    {
        if (activeHandler->key == list[i])
        {
            if (session->settings.mode == 1)
            {
                EnterState(0x10, 0);
                return;
            }
            EnterState(0x12, 0);
            return;
        }
    }
}

// The same body as CountryTable::GetCount, folded with it at 0x00433E40.
unsigned TextList::GetCount()
{
    Strings *a = strings;
    if (a != 0)
    {
        return a->size();
    }
    return 0;
}

// Linear search of the list for the entry whose code equals the given string.
// FUNCTION: 0x00431B50
CountryTableInterface::Entry *CountryTable::FindByCode(const char *code)
{
    for (unsigned int i = 0; i < GetCount(); i++)
    {
        Entry *item = GetAt(i);
        if (strcmp(item->code, code) == 0)
            return item;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431BC0_FUN_00431BC0.cpp
// Whether someone born on the given date is old enough for the country's
// first age limit, by the server's local date.
// FUNCTION: 0x00431BC0
bool CountryTable::vf08(const char *code, int day, int month, int year)
{
    Entry *item = FindByCode(code);
    if (!item)
        return false;
    int threshold = item->minimumAge;
    FeslDateTime *date = FUN_0041E260()->GetLocalServerTime();
    int years = date->year - year;
    int months = date->month - month;
    if (years < threshold)
        return false;
    return (years != threshold || (months >= 0 && (months != 0 || date->day - day >= 0))) ? true : false;
}

// The header declares the DirtySDK entry point without the (unused) parameters its callers push.
typedef unsigned(__cdecl *NetConnConnectCall)(int, int, int);

// From src/ThirdParty_Fesl/0x00431C20_FUN_00431C20.cpp
// FUNCTION: 0x00431C20
bool Fesl::CountryTable::vf0C(const char *code, int day, int month, int year)
{
    Entry *entry = FindByCode(code);
    if (!entry)
        return false;
    int threshold = entry->minimumAge2;
    FeslDateTime *date = FUN_0041E260()->GetLocalServerTime();
    int years = date->year - year;
    int months = date->month - month;
    if (years < threshold)
        return false;
    return (years != threshold || (months >= 0 && (months != 0 || date->day - day >= 0))) ? true : false;
}

namespace Fesl
{
// From src/ThirdParty_Fesl/0x00431C80_FUN_00431C80.cpp
// FUNCTION: 0x00431C80
void ConnectionState1::OnActivate(const void *arg)
{
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->InitializeServices();
    dispatcher->EnterState(3, arg);
}

// From src/ThirdParty_Fesl/0x00431CB0_FUN_00431CB0.cpp
// FUNCTION: 0x00431CB0
void ConnectionState2::OnActivate(const void *)
{
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->InitializeServices();
    dispatcher->EnterState(4, 0);
}

// FUNCTION: 0x00431CE0
void ConnectionState6::OnActivate(const void *arg)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 2;
    ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
    ConnectionStateListener *listener = machine;
    TransactorImpl *connection = static_cast<ConnectionStateMachine *>(dispatcher)->hub->feslTransactor;
    connection->stateNotifier->AddListener(listener, connection);
    static_cast<ConnectionStateMachine *>(dispatcher)->hub->ConnectFesl();
}

// From src/ThirdParty_Fesl/0x00431D30_FUN_00431D30.cpp
// Calls the global interface, then sends values 7 and 0 to the interface at
// offset 4.
// FUNCTION: 0x00431D30
void Fesl::ConnectionState6::vf20()
{
    DAT_00C1DA20->vf38();
    dispatcher->EnterState(7, 0);
}

// From src/ThirdParty_Fesl/0x00431D60_FUN_00431D60.cpp
// FUNCTION: 0x00431D60
void ConnectionState7::vf10()
{
    dispatcher->EnterState(9, 0);
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00431D70_FUN_00431D70.cpp
// FUNCTION: 0x00431D70
Fesl::CountryActivation &Fesl::CountryActivation::operator=(const CountryActivation &other)
{
    type = other.type;
    data = other.data;
    mode = other.mode;
    countryCode[0] = other.countryCode[0];
    countryCode[1] = other.countryCode[1];
    countryCode[2] = other.countryCode[2];
    countryCode[3] = other.countryCode[3];
    optInFlag = other.optInFlag;
    countryFlags = other.countryFlags;
    return *this;
}

namespace Fesl
{
// From src/ThirdParty_Fesl/0x00431DF0_FUN_00431DF0.cpp
// FUNCTION: 0x00431DF0
void Fesl::ConnectionState10::OnDeactivate(unsigned nextKey)
{
    ConnectionSession *session = static_cast<ConnectionStateMachine *>(dispatcher)->session;
    if (session->termsOfService != 0)
    {
        Allocator::GetInstance()->vf08_Free(session->termsOfService, 0);
        session->termsOfService = 0;
    }
}

// From src/ThirdParty_Fesl/0x00431E30_FUN_00431E30.cpp
// FUNCTION: 0x00431E30
void ConnectionState8::vf50()
{
    dispatcher->EnterState(7, 0);
}

// From src/ThirdParty_Fesl/0x00431E40_FUN_00431E40.cpp
// FUNCTION: 0x00431E40
void ConnectionState13::vf50()
{
    dispatcher->EnterState(0xc, 0);
}

// Handler 14: once the theater connection exists, listens for its state and starts the lookup; otherwise waits.
// From src/ThirdParty_Fesl/0x00431E50_FUN_00431E50.cpp
// FUNCTION: 0x00431E50
void ConnectionState14::OnActivate(const void *arg)
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    owner->connectionState = 4;
    if (hub->managers[3])
    {
        TransactorImpl *transactor = hub->theaterTransactor;
        transactor->stateNotifier->AddListener(this, transactor);
        hub->StartTheaterLookup();
        pending = false;
    }
    else
        pending = true;
}

// From src/ThirdParty_Fesl/0x00431EA0_FUN_00431EA0.cpp
// FUNCTION: 0x00431EA0
void ConnectionState14::vf0C()
{
    if (pending)
    {
        dispatcher->EnterState(15, 0);
    }
}

// From src/ThirdParty_Fesl/0x00431EC0_FUN_00431EC0.cpp
// FUNCTION: 0x00431EC0
void Fesl::ConnectionState17::vf18()
{
    dispatcher->EnterState(4, 0);
}

// From src/ThirdParty_Fesl/0x00431ED0_FUN_00431ED0.cpp
// FUNCTION: 0x00431ED0
void Fesl::ConnectionState16::vf1C()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->authBypassed = true;
    dispatcher->EnterState(7, 0);
}

// From src/ThirdParty_Fesl/0x00431EF0_FUN_00431EF0.cpp
// FUNCTION: 0x00431EF0
void Fesl::ConnectionState0::vf14()
{
    dispatcher->EnterState(1, 0);
}

// From src/ThirdParty_Fesl/0x00431F00_FUN_00431F00.cpp
// FUNCTION: 0x00431F00
void Fesl::ConnectionState0::vf18()
{
    dispatcher->EnterState(2, 0);
}

// Starts DirtySDK networking unless the dispatcher keeps it up (flag bit 0) or NetConn is already open.
// From src/ThirdParty_Fesl/0x00431F10_FUN_00431F10.cpp
// FUNCTION: 0x00431F10
int DefaultConnectionManager::vf36()
{
    if ((dispatcher->flags12C & 1) == 0)
    {
        if (DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0) == 0)
        {
            return DirtySDK::NetConnStartup(0);
        }
    }
    return 0;
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00431F40_FUN_00431F40.cpp
// Shuts the network down unless the dispatcher was told to keep it.
// FUNCTION: 0x00431F40
void DefaultConnectionManager::vf37()
{
    if ((dispatcher->flags12C & 1) == 0)
    {
        int status = DirtySDK::NetConnStatus(0x6f70656e, 0, 0, 0);
        if (status != 0)
        {
            DirtySDK::NetConnShutdown(0);
        }
    }
}

namespace Fesl
{
// From src/ThirdParty_Fesl/0x00431F70_FUN_00431F70.cpp
// FUNCTION: 0x00431F70
void Fesl::ConnectionState4::OnActivate(const void *arg)
{
    if (static_cast<ConnectionStateMachine *>(dispatcher)->connectionState != 5)
        DirtySDK::NetConnConnect(0, 0, 0);
    dispatcher->EnterState(5, 0);
}

} // namespace Fesl

// Invokes the callback with its receiver adjusted by the stored offset.
// From src/ThirdParty_Fesl/0x00431FA0_FUN_00431FA0.cpp
// FUNCTION: 0x00431FA0
void __cdecl Fesl::FUN_00431FA0(MemberCallback *volatile callback, volatile int status, volatile int value)
{
    MemberCallback *data = callback;
    int b = value;
    int a = status;
    data->storage.method(static_cast<char *>(data->receiver) + data->storage.words[1], a, b);
}

// From src/ThirdParty_Fesl/0x004320C0_FUN_004320C0.cpp
// FUNCTION: 0x004320C0
Fesl::LoginCredentials::LoginCredentials(const char *a, const char *b, const char *c, char flag)
{
    type = 2;
    CopyTextIfSet(a ? text04 : text04, a, sizeof(text04));
    CopyTextIfSet(b ? text84 : text84, b, sizeof(text84));
    CopyTextIfSet(c ? textA4 : textA4, c, sizeof(textA4));
    encrypted = flag;
}

// From src/ThirdParty_Fesl/0x00432150_FUN_00432150.cpp
// FUNCTION: 0x00432150
Fesl::LoginActivation::LoginActivation(const char *a, const char *b, const char *c, char flag) : type(3)
{
    data = LoginCredentials(a, b, c, flag);
}

// FUNCTION: 0x004321C0
Fesl::CountryActivation::CountryActivation(int mode, const LoginCredentials &data, bool optInFlag, int countryFlags)
    : type(4)
{
    this->data = data;
    int last = *(volatile int *)&countryFlags;
    int first = mode;
    bool flag = optInFlag;
    *(volatile int *)&this->countryFlags = last;
    *(volatile char *)&countryCode[0] = 0;
    *(volatile int *)&this->mode = first;
    *(volatile bool *)&this->optInFlag = flag;
}

// FUNCTION: 0x00432220
Fesl::SessionSettings &Fesl::SessionSettings::operator=(const SessionSettings &other)
{
    mode = other.mode;
    flags = other.flags;
    const char *src = other.names.text;
    char *dst = names.text;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    src += 0x400;
    dst += 0x400;
    if (!src)
        *dst = 0;
    else
        strncpy(dst, src, 0x40);
    enabled = other.enabled;
    flag449 = other.flag449;
    for (int i = 0; i < 16; ++i)
        locale[i] = other.locale[i];
    return *this;
}

namespace Fesl
{
// The handlers' default slots 20 and 21: the dispatcher re-enters its post-login state.
// FUNCTION: 0x004322B0
void ConnectionStateHandler::vf50()
{
    static_cast<ConnectionStateMachine *>(dispatcher)->ReenterState();
}

// Constructing the states emits their scalar deleting destructors here (the 0x10-byte states share 0x004322C0,
// the 0x14-byte ones 0x00432DF0).
// FUNCTION: 0x004322C0 Fesl::ConnectionState0::`scalar deleting destructor'
__forceinline ConnectionState0::ConnectionState0(StateMachine *owner) : ConnectionStateHandler(owner)
{
}

} // namespace Fesl

// FUNCTION: 0x004322F0
Fesl::SessionSettings::SessionSettings(const char *locale, int mode, int flags, const SessionNames *names)
{
    this->mode = mode;
    this->flags = flags;
    char *p = this->names.text;
    p[0] = 0;
    p[0x400] = 0;
    enabled = 0;
    flag449 = 0;
    if (names)
        this->names = *names;
    char *dst = this->locale;
    *dst = 0;
    if (!locale)
    {
        *dst = (char)(int)locale;
        return;
    }
    strncpy(dst, locale, 0x10);
}

// FUNCTION: 0x00432360
Fesl::NameRequest::NameRequest(const char *name, bool flag, const char **strings, int count)
{
    this->flag = flag;
    this->strings = 0;
    stringCount = 0;
    if (name != 0)
    {
        strncpy(this->name, name, 0x3f);
        this->name[0x3f] = 0;
    }
    SetStrings(strings, count);
}

// FUNCTION: 0x004323B0
inline Fesl::NameRequest::~NameRequest()
{
    SetStrings(0, 0);
}

// From src/ThirdParty_Fesl/0x004323C0_FUN_004323C0.cpp
// FUNCTION: 0x004323C0
void Fesl::ConnectionManagerImpl::Tick()
{
    if (dispatcher)
    {
        if (!(dispatcher->flags12C & 2))
            DirtySDK::NetConnIdle();
        ConnectionStateHandler *handler = dispatcher->activeHandler;
        if (handler)
            handler->vf0C();
    }
    vf40();
}

// FUNCTION: 0x00432400
void ConnectionManagerImpl::vf04(int value)
{
    if (GetConnectionState() != 5 && dispatcher && value != dispatcher->connectionMode)
    {
        dispatcher->connectionMode = value;
        union {
            void (ConnectionLifecycleListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionLifecycleListener::vf08};
        stateListeners.Notify1(cb.c, value);
    }
}

// From src/ThirdParty_Fesl/0x00432440_FUN_00432440.cpp
// FUNCTION: 0x00432440
void Fesl::ConnectionManagerImpl::vf07(const char *text)
{
    if (dispatcher)
    {
        char *dst = dispatcher->session->customText;
        if (!text)
        {
            *dst = 0;
        }
        else
        {
            strncpy(dst, text, 0x80);
        }
        dispatcher->activeHandler->vf18();
    }
}

// From src/ThirdParty_Fesl/0x00432490_FUN_00432490.cpp
// Forwards to slot 7 of the dispatcher's active handler.
// FUNCTION: 0x00432490
void ConnectionManagerImpl::vf08()
{
    ConnectionStateMachine *p = dispatcher;
    if (p != 0)
        p->activeHandler->vf1C();
}

// From src/ThirdParty_Fesl/0x004324B0_FUN_004324B0.cpp
// FUNCTION: 0x004324B0
void Fesl::ConnectionManagerImpl::vf12()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf24();
}

// FUNCTION: 0x004324D0
void ConnectionManagerImpl::vf13(int a, int b)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf34(a, b);
}

// FUNCTION: 0x004324F0
void ConnectionManagerImpl::vf14()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf10();
}

// FUNCTION: 0x00432510
void ConnectionManagerImpl::vf15(const char *value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf3C(value);
}

// FUNCTION: 0x00432530
void ConnectionManagerImpl::vf16(const char *countryCode)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf28(countryCode);
}

// From src/ThirdParty_Fesl/0x00432550_FUN_00432550.cpp
// FUNCTION: 0x00432550
void Fesl::ConnectionManagerImpl::vf17(bool value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf2C(value);
}

// From src/ThirdParty_Fesl/0x00432570_FUN_00432570.cpp
// FUNCTION: 0x00432570
void Fesl::ConnectionManagerImpl::vf18()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf30();
}

// From src/ThirdParty_Fesl/0x00432590_FUN_00432590.cpp
// FUNCTION: 0x00432590
void ConnectionManagerImpl::vf20(const char *nuid, const char *password, char encrypted)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf38(nuid, password, 0, encrypted);
}

// From src/ThirdParty_Fesl/0x004325C0_FUN_004325C0.cpp
// FUNCTION: 0x004325C0
void Fesl::ConnectionManagerImpl::vf19(const char *info)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf38(0, 0, info, 0);
}

// From src/ThirdParty_Fesl/0x004325E0_FUN_004325E0.cpp
// Forwards the argument to virtual slot 16 of the inner object's target, if
// present.
// FUNCTION: 0x004325E0
void Fesl::ConnectionManagerImpl::vf22(const char *value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf40(value);
}

// FUNCTION: 0x00432600
void ConnectionManagerImpl::vf21(const NameRequest *request)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf44(request);
}

// FUNCTION: 0x00432620
void ConnectionManagerImpl::vf23(char *value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf48(value);
}

// FUNCTION: 0x00432640
void ConnectionManagerImpl::vf09()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf4C();
}

// FUNCTION: 0x00432660
void ConnectionManagerImpl::vf10()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf50();
}

// FUNCTION: 0x00432680
void ConnectionManagerImpl::vf11()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf54();
}

// From src/ThirdParty_Fesl/0x004326A0_FUN_004326A0.cpp
// Frees the existing buffer and allocates a replacement for a positive size.
// FUNCTION: 0x004326A0
char *Fesl::ConnectionSession::AllocTermsOfService(int size)
{
    if (termsOfService)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(termsOfService, 0);
        termsOfService = 0;
    }
    if (size > 0)
        termsOfService = static_cast<char *>(Fesl::Allocator::GetInstance()->vf07_Allocate(size, 0));
    return termsOfService;
}

// Reports the error and tells the listeners which step failed.
// From src/ThirdParty_Fesl/0x00432700_FUN_00432700.cpp
// FUNCTION: 0x00432700
void ConnectionStateMachine::NotifyOperationError(int op, int error)
{
    if (error == 0xa0 || error == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, error);
    if (op == 2)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        union {
            void (ConnectionListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionListener::OnDisconnected};
        p->Notify1(cb.c, error);
        return;
    }
    if (op == 3)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        union {
            void (ConnectionListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionListener::vf18};
        p->Notify1(cb.c, error);
        return;
    }
    if (op == 4)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        union {
            void (ConnectionListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionListener::OnConnectionLost};
        p->Notify1(cb.c, error);
        return;
    }
    if (op == 5)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        union {
            void (ConnectionListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionListener::OnTermsOfServiceError};
        p->Notify1(cb.c, error);
        return;
    }
    if (op == 6)
    {
        union {
            ListenerStatus3 m;
            ListenerList::Callback3 c;
        } cb = {static_cast<ListenerStatus3>(&ConnectionListener::OnLoginFailed)};
        (overrideListeners ? overrideListeners : &listeners)->Notify3(cb.c, error, 0, 0);
        return;
    }
    if (op == 7)
    {
        union {
            ListenerStatus3 m;
            ListenerList::Callback3 c;
        } cb = {static_cast<ListenerStatus3>(&ConnectionListener::OnAuthFailed)};
        (overrideListeners ? overrideListeners : &listeners)->Notify3(cb.c, error, 0, 0);
        return;
    }
    if (op == 8)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        union {
            void (ConnectionListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionListener::OnPersonaListFailed};
        p->Notify1(cb.c, error);
        return;
    }
    if (op == 9)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        union {
            void (ConnectionListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionListener::OnLoginError};
        p->Notify1(cb.c, error);
        return;
    }
    if (op == 10)
    {
        ListenerList *p = overrideListeners;
        if (!p)
            p = &listeners;
        union {
            void (ConnectionListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionListener::vf34};
        p->Notify1(cb.c, error);
    }
}

namespace Fesl
{
// FUNCTION: 0x00432860 Fesl::ConnectionState7::`scalar deleting destructor'
__forceinline ConnectionState7::ConnectionState7(StateMachine *owner)
    : ConnectionStateHandler(owner), pendingRequestId(0)
{
}

// FUNCTION: 0x00432890 Fesl::ConnectionState8::`scalar deleting destructor'
__forceinline ConnectionState8::ConnectionState8(StateMachine *owner) : ConnectionStateHandler(owner), type(3)
{
}

// FUNCTION: 0x004328C0
void ConnectionState9::vf28(const char *countryCode)
{
    AccountInfo *account = static_cast<ConnectionStateMachine *>(dispatcher)->session->account;
    char *country = account->country;
    if (!countryCode)
        *country = 0;
    else
        strncpy(country, countryCode, 4);
    CountryTable *countries = static_cast<ConnectionStateMachine *>(dispatcher)->session->countries;
    for (unsigned i = 0; i < countries->GetCount(); ++i)
    {
        CountryTableInterface::Entry *entry = countries->GetAt(i);
        if (strcmp(countryCode, entry->code) == 0)
        {
            account->flag33C = static_cast<char>(entry->defaultOptIn);
            break;
        }
    }
    CountryActivation record(1, countryCode);
    dispatcher->EnterState(10, &record);
}

// From src/ThirdParty_Fesl/0x00432A00_FUN_00432A00.cpp
// FUNCTION: 0x00432A00
ConnectionState10::ConnectionState10(StateMachine *owner) : ConnectionStateHandler(owner)
{
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00432A90_FUN_00432A90.cpp
// Dispatches an event or invokes the virtual handler based on the argument and
// state.
// FUNCTION: 0x00432A90
void Fesl::ConnectionState10::vf2C(bool value)
{
    if (value)
    {
        if (record.mode == 1)
        {
            FeslEvent event;
            event.createFlags = 0;
            event.send = 0;
            event.flag9 = 0;
            event.type = 5;
            dispatcher->EnterState(11, &event);
        }
        else
        {
            dispatcher->EnterState(7, &record.data);
        }
    }
    else
    {
        vf50();
    }
}

namespace Fesl
{
// States 9, 12 and 18 share these bodies with states 8 and 0 (0x00431E30, 0x00431EF0, 0x00431F00).
void ConnectionState9::vf50()
{
    dispatcher->EnterState(7, 0);
}

void ConnectionState12::vf50()
{
    dispatcher->EnterState(7, 0);
}

} // namespace Fesl

struct State10ActivationData
{
    int a, b, c, d;
    bool e;
};

// Dispatches a callback with the current value when enabled.
// FUNCTION: 0x00432B00
void Fesl::ConnectionState10::vf50()
{
    if (record.optInFlag)
    {
        State10ActivationData data = {0, 0, 0, record.countryFlags, true};
        dispatcher->EnterState(0x12, &data);
    }
    else
    {
        dispatcher->EnterState(7, 0);
    }
}

namespace Fesl
{
// FUNCTION: 0x00432B50 Fesl::ConnectionState11::`scalar deleting destructor'
__forceinline ConnectionState11::ConnectionState11(StateMachine *owner) : ConnectionStateHandler(owner)
{
    pendingRequestId = 0;
    createFlags = 0;
    clearText = false;
    reportError = false;
    error = 0;
    flag1A = 0;
}

// From src/ThirdParty_Fesl/0x00432B80_FUN_00432B80.cpp
// Clears the pending account text, enters the error state, or enters state 7.
// FUNCTION: 0x00432B80
void ConnectionState11::vf50()
{
    if (clearText)
    {
        strncpy(static_cast<ConnectionStateMachine *>(dispatcher)->session->account->textA0, "", 128);
        clearText = 0;
        vf4C();
    }
    else if (reportError)
    {
        ConnectionState18::Activation r;
        r.action = error;
        r.type = 0;
        r.operation = 0;
        r.errorCode = 0;
        r.reopenFlag = 1;
        dispatcher->EnterState(0x12, &r);
    }
    else
    {
        dispatcher->EnterState(7, 0);
    }
}

} // namespace Fesl

// Tells the listeners about the session's account: slot 19 when the text is to be cleared, else slot 18.
// From src/ThirdParty_Fesl/0x00432C10_FUN_00432C10.cpp
// FUNCTION: 0x00432C10
void ConnectionState11::vf4C()
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    int account = reinterpret_cast<int>(owner->session->account);
    if (clearText != 0)
    {
        union {
            void (ConnectionListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionListener::vf4C};
        ActiveListeners(owner)->Notify1(cb.c, account);
    }
    else
    {
        union {
            void (ConnectionListener::*m)(int);
            ListenerList::Callback1 c;
        } cb = {&ConnectionListener::OnAccountCreated};
        ActiveListeners(owner)->Notify1(cb.c, account);
    }
}

namespace Fesl
{
// From src/ThirdParty_Fesl/0x00432C50_FUN_00432C50.cpp
// Tells the connection listeners about the persona list.
// FUNCTION: 0x00432C50
void ConnectionState12::vf4C()
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    void *personas = owner->session->list08;
    ListenerList *targets = owner->overrideListeners;
    if (targets == 0)
    {
        targets = &owner->listeners;
    }
    union {
        void (ConnectionListener::*m)(void *);
        ListenerList::Callback1 c;
    } cb = {&ConnectionListener::OnPersonaListReceived};
    targets->Notify1(cb.c, (int)personas);
}

} // namespace Fesl

// Passes the session's first string list and the record to the listeners (slot 23).
// From src/ThirdParty_Fesl/0x00432C70_FUN_00432C70.cpp
// FUNCTION: 0x00432C70
void ConnectionState13::vf4C()
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    void *list = owner->session->list04;
    union {
        void (ConnectionListener::*m)(void *, void *);
        ListenerList::Callback2 c;
    } cb = {&ConnectionListener::OnPersonaNameSuggested};
    (owner->overrideListeners ? owner->overrideListeners : &owner->listeners)->Notify2(cb.c, (int)list, (int)record);
}

namespace Fesl
{
// FUNCTION: 0x00432CA0 Fesl::ConnectionState14::`scalar deleting destructor'
inline ConnectionState14::ConnectionState14(StateMachine *owner) : ConnectionStateHandler(owner)
{
    pending = false;
}

// FUNCTION: 0x00432CE0 Fesl::ConnectionState16::`scalar deleting destructor'
__forceinline ConnectionState16::ConnectionState16(StateMachine *owner) : ConnectionStateHandler(owner)
{
    reason = 0;
    pending = false;
}

// FUNCTION: 0x00432D10
void ConnectionState16::OnActivate(const void *value)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 3;
    pending = true;
    const Activation *activation = static_cast<const Activation *>(value);
    const Activation *a = activation ? (activation->type == 1 ? activation : 0) : 0;
    if (activation)
        reason = a->reason;
    else
        reason = 0;
}

// FUNCTION: 0x00432D50 Fesl::ConnectionState18::`scalar deleting destructor'
__forceinline ConnectionState18::ConnectionState18(StateMachine *owner) : ConnectionStateHandler(owner)
{
    active = false;
}

// From src/ThirdParty_Fesl/0x00432D80_FUN_00432D80.cpp
// Copies a type-0 activation or clears the record.
// FUNCTION: 0x00432D80
inline void ConnectionState18::OnActivate(const void *value)
{
    const Activation *p = static_cast<const Activation *>(value);
    if (p)
    {
        const Activation *src = (const Activation *)(~((p->type != 0) ? ~0u : 0u) & (unsigned)p);
        activation = *src;
    }
    else
    {
        Activation temp;
        activation = temp;
    }
    active = 1;
}

// FUNCTION: 0x00432DF0 Fesl::ConnectionState3::`scalar deleting destructor'
__forceinline ConnectionState3::ConnectionState3(StateMachine *owner) : ConnectionStateHandler(owner)
{
    connected = false;
}

// Creates the connection states and registers each with the dispatcher under its key.
// FUNCTION: 0x00432E20
void DefaultConnectionManager::RegisterStates()
{
    StateMachine *machine = dispatcher;
    machine->RegisterHandler(0, new ConnectionState0(machine));
    machine->RegisterHandler(1, new ConnectionState1(machine));
    machine->RegisterHandler(2, new ConnectionState2(machine));
    machine->RegisterHandler(3, new ConnectionState3(machine));
    machine->RegisterHandler(4, new ConnectionState4(machine));
    machine->RegisterHandler(6, new ConnectionState6(machine));
    machine->RegisterHandler(5, new ConnectionState5(machine));
    machine->RegisterHandler(7, new ConnectionState7(machine));
    machine->RegisterHandler(8, new ConnectionState8(machine));
    machine->RegisterHandler(9, new ConnectionState9(machine));
    machine->RegisterHandler(10, new ConnectionState10(machine));
    machine->RegisterHandler(11, new ConnectionState11(machine));
    machine->RegisterHandler(12, new ConnectionState12(machine));
    machine->RegisterHandler(13, new ConnectionState13(machine));
    machine->RegisterHandler(14, new ConnectionState14(machine));
    machine->RegisterHandler(15, new ConnectionState15(machine));
    machine->RegisterHandler(17, new ConnectionState17(machine));
    machine->RegisterHandler(16, new ConnectionState16(machine));
    machine->RegisterHandler(18, new ConnectionState18(machine));
}

} // namespace Fesl

// Dispatches a callback to live entries and the extra entry.
// FUNCTION: 0x00433210
void Fesl::ListenerList::Notify(Callback callback)
{
    void **end = entries.end();
    ++dispatchDepth;
    for (void **entry = entries.begin(); entry != end; ++entry)
    {
        if (*entry)
        {
            callback(*entry);
        }
    }
    if (extraEntry)
    {
        callback(extraEntry);
    }
    --dispatchDepth;
}

// FUNCTION: 0x00433250
unsigned Fesl::ListenerList::GetCount() const
{
    unsigned count = 0;
    for (void *const *entry = entries.begin(); entry != entries.end(); ++entry)
        ++count;
    return count;
}

// The string copy the FESL callers share. The exe's AllocateSelf(n + 1) is inline here.
// FUNCTION: 0x00433270 eastl::basic_string<char>::RangeInitialize
template <> inline void eastl::string::RangeInitialize(const char *pBegin, const char *pEnd)
{
    const size_type n = (size_type)(pEnd - pBegin);
    const size_type capacity = n + 1;
    if (capacity > 1)
    {
        mpBegin = DoAllocate(capacity);
        mpEnd = mpBegin;
        mpCapacity = mpBegin + capacity;
    }
    else
        AllocateSelf();
    mpEnd = CharStringUninitializedCopy(pBegin, pEnd, mpBegin);
    *mpEnd = 0;
}

// Searches the listener list and clears the matching entry.
// From src/ThirdParty_Fesl/0x004332E0_FUN_004332E0.cpp
// FUNCTION: 0x004332E0
void ConnectionManagerImpl::RemoveConnectionListener(ConnectionListener *listener)
{
    if (listener)
    {
        void **p = listeners.entries.begin();
        void **end = listeners.entries.end();
        if (p != end)
        {
            do
            {
                if (*p == listener)
                {
                    *p = 0;
                    return;
                }
                ++p;
            } while (p != end);
        }
    }
}

// From src/ThirdParty_Fesl/0x00433310_FUN_00433310.cpp
// Clears a matching listener from the state listeners.
// FUNCTION: 0x00433310
void ConnectionManagerImpl::RemoveStateListener(ConnectionLifecycleListener *listener)
{
    void *value = listener;
    if (value != 0)
    {
        void **p = stateListeners.entries.begin();
        void **end = stateListeners.entries.end();
        if (p != end)
        {
            for (;;)
            {
                if (*p == value)
                    break;
                ++p;
                if (p != end)
                    continue;
                else
                    return;
            }
            *p = 0;
        }
    }
}

// FUNCTION: 0x00433340
void ConnectionManagerImpl::vf06(const SessionSettings *settings)
{
    if (dispatcher)
    {
        dispatcher->session->settings = *settings;
        dispatcher->activeHandler->vf14();
    }
}

// FUNCTION: 0x00433370
int Fesl::ConnectionStateMachine::StartSession()
{
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->InitializeInitTimeServices();
    ListenerList *list = DAT_00C1DA20->GetStateListeners();
    union {
        void (ConnectionLifecycleListener::*m)();
        ListenerList::Callback c;
    } cb = {&ConnectionLifecycleListener::vf04};
    list->Notify(cb.c);
    for (unsigned i = 0; i < list->GetCount(); ++i)
    {
        ConnectionLifecycleListener *listener = static_cast<ConnectionLifecycleListener *>(list->entries[i]);
        if (listener->vf24() == 5)
            return listener->vf2C();
    }
    EnterState(0, 0);
    return 0;
}

namespace Fesl
{
// FUNCTION: 0x00433400
void ConnectionState7::vf4C()
{
    union {
        void (ConnectionListener::*m)();
        ListenerList::Callback c;
    } cb = {&ConnectionListener::OnConnected};
    static_cast<ConnectionStateMachine *>(dispatcher)->GetListeners()->Notify(cb.c);
}

// FUNCTION: 0x00433420
void ConnectionState8::OnActivate(const void *value)
{
    const LoginActivation *activation = static_cast<const LoginActivation *>(value);
    data = (activation ? (activation->type == 3 ? activation : 0) : 0)->data;
    union {
        void (ConnectionListener::*m)();
        ListenerList::Callback c;
    } cb = {&ConnectionListener::vf50};
    static_cast<ConnectionStateMachine *>(dispatcher)->GetListeners()->Notify(cb.c);
}

// Dispatches slot 20 to the active connection listeners.
// FUNCTION: 0x00433470
void Fesl::ConnectionState8::vf4C()
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    ListenerList *listeners = owner->overrideListeners;
    if (!listeners)
        listeners = &owner->listeners;
    union {
        void (ConnectionListener::*m)();
        ListenerList::Callback c;
    } cb = {&ConnectionListener::vf50};
    listeners->Notify(cb.c);
}

// FUNCTION: 0x00433490 Fesl::ConnectionState13::`scalar deleting destructor'

// FUNCTION: 0x004334E0
void ConnectionState13::vf44(const NameRequest *source)
{
    if (!pendingRequestId)
    {
        ConnectionState12::Activation activation(1);
        activation.record.CopyFrom(source);
        dispatcher->EnterState(12, &activation);
    }
}

// From src/ThirdParty_Fesl/0x00433580_FUN_00433580.cpp
// FUNCTION: 0x00433580
void ConnectionState15::OnActivate(const void *arg)
{
    union {
        void (ConnectionLifecycleListener::*m)();
        ListenerList::Callback c;
    } cb = {&ConnectionLifecycleListener::vf10};
    DAT_00C1DA20->GetStateListeners()->Notify(cb.c);
}

// From src/ThirdParty_Fesl/0x004335A0_FUN_004335A0.cpp
// FUNCTION: 0x004335A0
void ConnectionState16::vf0C()
{
    if (pending != 0)
    {
        ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        ListenerList *target = owner->overrideListeners;
        if (target == 0)
        {
            target = &owner->listeners;
        }
        union {
            void (ConnectionListener::*m)();
            ListenerList::Callback c;
        } cb = {&ConnectionListener::OnAuthNotReady};
        target->Notify(cb.c);
        pending = 0;
    }
}

// FUNCTION: 0x004335D0
void ConnectionState18::vf0C()
{
    if (active && static_cast<ConnectionStateMachine *>(dispatcher)->pendingOps <= 0)
    {
        union {
            void (ConnectionLifecycleListener::*m)();
            ListenerList::Callback c;
        } cb = {&ConnectionLifecycleListener::vf18};
        DAT_00C1DA20->GetStateListeners()->Notify(cb.c);
        ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
        if (machine->connectionState || machine->networkState)
        {
            DAT_00C1DA20->vf39();
            static_cast<ConnectionStateMachine *>(dispatcher)->hub->DisconnectFesl();
            static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 0;
            static_cast<ConnectionStateMachine *>(dispatcher)->networkState = 0;
        }
        if (!static_cast<ConnectionStateMachine *>(dispatcher)->keepNetworkUp)
            DirtySDK::NetConnDisconnect();
        static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->ShutdownConnectTimeServices();
        if (!activation.action)
        {
            if (!activation.operation)
            {
                union {
                    void (ConnectionListener::*m)();
                    ListenerList::Callback c;
                } cb = {&ConnectionListener::OnConnectionClosed};
                static_cast<ConnectionStateMachine *>(dispatcher)->GetListeners()->Notify(cb.c);
            }
            else
                static_cast<ConnectionStateMachine *>(dispatcher)
                    ->NotifyOperationError(activation.operation, activation.errorCode);
        }
        static_cast<ConnectionStateMachine *>(dispatcher)->tosVersion[0] = 0;
        static_cast<ConnectionStateMachine *>(dispatcher)->closing = false;
        Debug::GetInstance()->vf28();
        active = false;
        if (activation.action == 2)
            dispatcher->EnterState(2, 0);
        else if (activation.action == 1)
        {
            Reopen reopen;
            reopen.reopenFlag = activation.reopenFlag;
            reopen.type = 8;
            dispatcher->EnterState(1, &reopen);
        }
    }
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00433700_FUN_00433700.cpp
// Wraps the receiver and member callback and forwards the request to virtual
// slot 2.
// FUNCTION: 0x00433700
void TransactorImpl::SendRequest(TxnPacket *request, AchievementManagerImpl *receiver, DefinitionCallback method,
                                 int flags, int timeout)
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

// Copies a record's text, flag and strings into a type-7 record.
// From src/ThirdParty_Fesl/0x00433760_FUN_00433760.cpp
// FUNCTION: 0x00433760
NameActivation::NameActivation(const NameRequest *source) : type(7), record(source)
{
}

namespace Fesl
{
// FUNCTION: 0x004337B0 Fesl::ConnectionState12::`scalar deleting destructor'

}

// Frees each entry, the vector's storage and the vector.
// FUNCTION: 0x00433800
void Fesl::CountryStore::Clear()
{
    if (entries)
    {
        for (Entries::iterator it = entries->begin(), end = entries->end(); it != end; ++it)
            Allocator::GetInstance()->vf08_Free(*it, 0);
        entries->Entries::~Entries();
        Allocator::GetInstance()->vf08_Free(entries, 0);
        entries = 0;
    }
}

inline Fesl::CountryStore::~CountryStore()
{
    Clear();
}

inline Fesl::CountryTable::CountryTable()
{
}

namespace Fesl
{
// From src/ThirdParty_Fesl/0x00433870_FUN_00433870.cpp
// Frees the session's country entries.
// FUNCTION: 0x00433870
void ConnectionState9::OnDeactivate(unsigned)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->session->countries->Clear();
}

} // namespace Fesl

// Releases each entry, its backing storage, and the containing list.
// FUNCTION: 0x00433890
void Fesl::TextStore::Clear()
{
    if (strings)
    {
        Strings::iterator end = strings->end();
        for (Strings::iterator p = strings->begin(); p != end; ++p)
        {
            (*p)->eastl::string::~basic_string();
            Fesl::Allocator::GetInstance()->vf08_Free(*p, 0);
        }
        strings->Strings::~Strings();
        Fesl::Allocator::GetInstance()->vf08_Free(strings, 0);
        strings = 0;
    }
}

inline Fesl::TextStore::~TextStore()
{
    Clear();
}

inline Fesl::TextList::TextList()
{
}

// VC8 emits the member deleting destructor when constructing the manager.
// FUNCTION: 0x00433920 Fesl::ListenerList::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x00433970_FUN_00433970.cpp
// FUNCTION: 0x00433970
ConnectionManagerImpl::ConnectionManagerImpl(ConnectionStateMachine *owner) : dispatcher(owner)
{
    if (dispatcher != 0)
    {
        dispatcher->overrideListeners = &listeners;
    }
}

// From src/ThirdParty_Fesl/0x004339E0_FUN_004339E0.cpp
// FUNCTION: 0x004339E0
__int64 ConnectionManagerImpl::vf30()
{
    return serverTimeOffset;
}

// Clears the dispatcher's listener override, then destroys the two listener lists and the two date-times.
// From src/ThirdParty_Fesl/0x004339F0_FUN_004339F0.cpp
// FUNCTION: 0x004339F0
Fesl::ConnectionManagerImpl::~ConnectionManagerImpl()
{
    if (dispatcher)
        dispatcher->overrideListeners = 0;
}

// From src/ThirdParty_Fesl/0x00433A80_FUN_00433A80.cpp
// FUNCTION: 0x00433A80
CountryTableInterface::Entry *CountryTable::GetAt(unsigned index)
{
    return (*entries)[index];
}

// FUNCTION: 0x00433A90
void Fesl::ConnectionSession::Reset()
{
    *account = Fesl::AccountInfo();
    countries->Clear();
    list04->Clear();
    list08->Clear();
    if (termsOfService != 0)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(termsOfService, 0);
        termsOfService = 0;
    }
    text46C[0] = 0;
    name86C[0] = 0;
}

namespace Fesl
{
void ConnectionState18::vf14()
{
    dispatcher->EnterState(1, 0);
}

void ConnectionState18::vf18()
{
    dispatcher->EnterState(2, 0);
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00433B10_FUN_00433B10.cpp
// Records an error and notifies the receiver.
// FUNCTION: 0x00433B10
void Fesl::ConnectionStateMachine::ReportError(int error, int severity, int category, const char *message)
{
    if (!closing)
    {
        closing = true;
        SystemService *system = DAT_00C1D9E4->GetService6();
        if (system)
        {
            int bufferStorage[64];
            char *buffer = (char *)bufferStorage;
            buffer[0] = 0;
            memset(buffer + 1, 0, 255);
            TxnPacket request(buffer, 256);
            int textStorage[32];
            char *text = (char *)textStorage;
            if (!*message)
            {
                text[0] = 0;
                memset(text + 1, 0, 127);
                sprintf(text, "ErrType=%d ErrCode=%d", severity, error);
                system->Goodbye(&request, category, text);
            }
            else
                system->Goodbye(&request, category, message);
            system->vf00()->Send(&request);
        }
        ErrorStateActivation event;
        event.c = error;
        text84First = 0;
        event.a = 0;
        event.b = severity;
        event.d = 0;
        event.e = 0;
        EnterState(0x12, &event);
        session->Reset();
        authBypassed = 0;
    }
}

// From src/ThirdParty_Fesl/0x00433C50_FUN_00433C50.cpp
// Handles connection state notifications and reports connection errors.
// FUNCTION: 0x00433C50
void Fesl::ConnectionStateMachine::OnStateChange(int state, TransactorImpl *connection, int *error)
{
    if (state != 0)
    {
        if (state == 4 && connection == hub->feslTransactor)
        {
            transportConnected = true;
            activeHandler->vf20();
        }
        return;
    }
    if (closing)
        return;
    if (error)
    {
        int e = *error;
        if (e == -205)
            return;
        int severity = 4;
        if (e == -201 || e == -203 || e == -202)
            severity = 2;
        if (connection == hub->feslTransactor)
            Fesl::Debug::GetInstance()->Write("FeslConn broken\n");
        else if (connection == hub->theaterTransactor)
            Fesl::Debug::GetInstance()->Write("TheaterConn broken\n");
        ReportError(e, severity, 5, "");
    }
    else
    {
        ReportError(-205, 4, 5, "");
    }
}

namespace Fesl
{
// FUNCTION: 0x00433D40
void ConnectionState12::OnDeactivate(unsigned nextKey)
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
        record = 0;
    }
    static_cast<ConnectionStateMachine *>(dispatcher)->session->list08->Clear();
}

// FUNCTION: 0x00433D90
void ConnectionState13::OnDeactivate(unsigned nextKey)
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
        record = 0;
    }
    static_cast<ConnectionStateMachine *>(dispatcher)->session->list04->Clear();
}

} // namespace Fesl

// FUNCTION: 0x00433DE0 Fesl::ConnectionManagerImpl::`scalar deleting destructor'

// From src/ThirdParty_Fesl/0x00433E10_FUN_00433E10.cpp
// Reports a category and message through the dispatcher with no error code.
// FUNCTION: 0x00433E10
void ConnectionManagerImpl::vf24(int category, const char *message)
{
    if (dispatcher)
        dispatcher->ReportError(0, 0, category, message);
}

// From src/ThirdParty_Fesl/0x00433E30_FUN_00433E30.cpp
// FUNCTION: 0x00433E30
void ConnectionManagerImpl::ReportError(int error, int severity, int category, const char *message)
{
    if (dispatcher)
        dispatcher->ReportError(error, severity, category, message);
}

// From src/ThirdParty_Fesl/0x00433E40_FUN_00433E40.cpp
// Returns the entry count, or 0 without a vector.
// FUNCTION: 0x00433E40
unsigned CountryTable::GetCount()
{
    Entries *a = entries;
    if (a != 0)
    {
        return a->size();
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00433E60_FUN_00433E60.cpp
// FUNCTION: 0x00433E60
const char *TextList::GetAt(unsigned index)
{
    return (*strings)[index]->c_str();
}

// From src/ThirdParty_Fesl/0x00433E80_FUN_00433E80.cpp
// Frees the entries (0x00433800), restores the interface table 0x00AE4B64 and
// frees the list with FESL::Free (emitted by ConnectionSession::ConnectionSession).
// FUNCTION: 0x00433E80 Fesl::CountryTable::`scalar deleting destructor'

// Ends the session when one is active, then tells the state listeners (slot 7) and resets the title's subobject.
// From src/ThirdParty_Fesl/0x00433EC0_FUN_00433EC0.cpp
// FUNCTION: 0x00433EC0
void ConnectionStateMachine::EndSession()
{
    if (activeHandler && (connectionState || networkState))
    {
        ReportError(0, 0, 5, "");
        ConnectionStateHandler *handler = activeHandler;
        if (handler)
            handler->vf0C();
    }
    union {
        void (ConnectionLifecycleListener::*m)();
        ListenerList::Callback c;
    } cb = {&ConnectionLifecycleListener::vf1C};
    DAT_00C1DA20->GetStateListeners()->Notify(cb.c);
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->ShutdownInitTimeServices();
}

// Sends a state message through the dispatcher unless it is busy.
// From src/ThirdParty_Fesl/0x00433F20_FUN_00433F20.cpp
// FUNCTION: 0x00433F20
bool ConnectionStateHandler::FUN_00433F20(int status)
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    unsigned st = LoadStatus(&owner->session->settings.mode);
    if ((st == 0 || st == 1) && owner->authBypassed == 0)
    {
        if (st == 1)
        {
            struct
            {
                unsigned type;
                int value;
            } m;
            m.type = st;
            m.value = status;
            owner->EnterState(0x10, &m);
            return true;
        }
        owner->ReportError(-220, 2, 5, "");
        return true;
    }
    return false;
}

// From src/ThirdParty_Fesl/0x00433F90_FUN_00433F90.cpp
// Reads fields, reports a result, and frees the copied field names.
// FUNCTION: 0x00433F90
int Fesl::ConnectionStateHandler::CompleteLogin(Fesl::TxnPacket *input)
{
    int count;
    int value;
    ErrorContainerReader fields(input);
    count = 0;
    value = 0;
    struct Buffer
    {
        int data[32];
    } buffer;
    char *name = (char *)&buffer;
    char *names[32];
    AccountErrorField pairs[32];
    while (fields.ReadNext(name, &value, 128))
    {
        int length = strlen(name);
        char *copy = (char *)Fesl::Allocator::GetInstance()->vf07_Allocate(length + 1, 2);
        names[count] = copy;
        {
            char *src = name;
            char *dst = copy;
            char c;
            do
            {
                c = *src++;
                *dst++ = c;
            } while (c);
        }
        pairs[count].name = copy;
        pairs[count].value = value;
        if (++count >= 32)
            break;
    }
    unsigned code = input->GetStatus();
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    Fesl::ConnectionStateMachine *machine = static_cast<Fesl::ConnectionStateMachine *>(dispatcher);
    Fesl::ListenerList *target = machine->overrideListeners ? machine->overrideListeners : &machine->listeners;
    target->Notify3((ListenerList::Callback3)Fesl::ListenerSlot(&Fesl::ConnectionListener::OnAuthFailed),
                    input->GetStatus(), count, reinterpret_cast<int>(pairs));
    for (int i = 0; i < count; ++i)
        Fesl::Allocator::GetInstance()->vf08_Free(names[i], 2);
    return 0x15;
}

static __forceinline Fesl::ListenerList *ListenersOf(Fesl::ConnectionStateMachine *owner)
{
    return owner->overrideListeners ? owner->overrideListeners : &owner->listeners;
}

static __forceinline void NotifyConnectionReady(Fesl::ListenerList *l)
{
    void (Fesl::ConnectionListener::*callback)() = &Fesl::ConnectionListener::vf08;
    void **p = l->entries.begin();
    void **end = l->entries.end();
    ++l->dispatchDepth;
    while (p != end)
    {
        if (*p)
            (static_cast<Fesl::ConnectionListener *>(*p)->*callback)();
        ++p;
    }
    if (l->extraEntry)
        (static_cast<Fesl::ConnectionListener *>(l->extraEntry)->*callback)();
    --l->dispatchDepth;
}

// FUNCTION: 0x004340E0
void Fesl::ConnectionState5::OnActivate(const void *unused)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->networkState = 1;
    union {
        void (ConnectionLifecycleListener::*m)();
        ListenerList::Callback c;
    } cb = {&ConnectionLifecycleListener::vf14};
    DAT_00C1DA20->GetStateListeners()->Notify(cb.c);
    ListenerList *list = DAT_00C1DA20->GetStateListeners();
    bool ok = true;
    unsigned i = 0;
    while (ok && i < list->GetCount())
    {
        ConnectionLifecycleListener *p = static_cast<ConnectionLifecycleListener *>(list->entries[i]);
        int state = p->vf28();
        if (state == 5)
        {
            ConnectionStateMachine *target = static_cast<ConnectionStateMachine *>(dispatcher);
            int value = p->vf30();
            target->ReportError(value, 3, 5, "");
            return;
        }
        ok = state == 0 || state == 3;
        ++i;
    }
    if (ok)
    {
        static_cast<ConnectionStateMachine *>(dispatcher)->networkState = 2;
        NotifyConnectionReady(ListenersOf(static_cast<ConnectionStateMachine *>(dispatcher)));
        dispatcher->EnterState(0x11, 0);
    }
}

ServiceHubImpl *FUN_0041E250();

// FUNCTION: 0x004341F0
void Fesl::ConnectionState7::FUN_004341F0(TxnPacket *input, int unused)
{
    pendingRequestId = 0;
    SessionSettings *settings = &static_cast<ConnectionStateMachine *>(dispatcher)->session->settings;
    if (input->GetStatus() == 0)
    {
        LoginReply msg(input);
        char *dst = static_cast<ConnectionStateMachine *>(dispatcher)->session->text46C;
        __assume(dst != 0);
        strncpy(dst, msg.encryptedLoginInfo, 1024);
        UserManagerImpl *users = static_cast<UserManagerImpl *>(FUN_0041E250()->GetManager5());
        users->SetCurrentUser(msg.nuid, msg.userId);
        char *dst2 = static_cast<ConnectionStateMachine *>(dispatcher)->sessionText;
        __assume(dst2 != 0);
        strncpy(dst2, msg.lkey, 128);
        if (!static_cast<ConnectionStateMachine *>(dispatcher)->authBypassed)
        {
            if (settings->names.shortText[0])
            {
                ConnectionState12::Activation activation(2);
                const char *p = settings->names.shortText;
                if (!p)
                    activation.name[0] = 0;
                else
                    strncpy(activation.name, p, 64);
                dispatcher->EnterState(12, &activation);
                return;
            }
            if (settings->mode == 0 || settings->mode == 1)
            {
                FUN_00433F20(-220);
                return;
            }
        }
        dispatcher->EnterState(12, 0);
        return;
    }
    if (input->GetStatus() == 120)
    {
        LoginActivation out(data.text04, data.text84, data.textA4, data.encrypted);
        dispatcher->EnterState(8, &out);
        return;
    }
    if (input->GetStatus() == 260)
    {
        CountryActivation out(0, data, false, 0);
        dispatcher->EnterState(10, &out);
        return;
    }
    if (!FUN_00433F20(input->GetStatus()))
    {
        if (input->GetStatus() == 21)
        {
            CompleteLogin(input);
            return;
        }
        ConnectionStateMachine *t = static_cast<ConnectionStateMachine *>(dispatcher);
        unsigned code = input->GetStatus();
        if (code == 160 || code == 163)
            FUN_0041E7E0(0x41434354, 0x45525252, code);
        ListenerList *p = t->GetListeners();
        p->Notify3((ListenerList::Callback3)Fesl::ListenerSlot(&ConnectionListener::OnAuthFailed), code, 0, 0);
    }
}

static __forceinline void NotifyAuthFailed(Fesl::ConnectionStateMachine *owner, int code)
{
    ListenersOf(owner)->Notify3(&Fesl::ConnectionListener::OnAuthFailed, code, 0, 0);
}

static __forceinline void NotifyTermsOfServiceError(Fesl::ConnectionStateMachine *owner, int code)
{
    ListenersOf(owner)->Notify1(&Fesl::ConnectionListener::OnTermsOfServiceError, code);
}

static __forceinline void NotifyTermsOfServiceReceived(Fesl::ConnectionStateMachine *owner, char *text)
{
    ListenersOf(owner)->Notify1(&Fesl::ConnectionListener::OnTermsOfServiceReceived, static_cast<void *>(text));
}

static __forceinline void NotifyLoginFailed(Fesl::ConnectionStateMachine *owner, int code)
{
    ListenersOf(owner)->Notify3(&Fesl::ConnectionListener::OnLoginFailed, code, 0, 0);
}

static __forceinline void NotifyLoginFailed(Fesl::ConnectionStateMachine *owner, int code, int count, void *errors)
{
    ListenersOf(owner)->Notify3(&Fesl::ConnectionListener::OnLoginFailed, code, count, reinterpret_cast<int>(errors));
}

static __forceinline void NotifyAccountNeedsParent(Fesl::ConnectionStateMachine *owner, int account)
{
    ListenersOf(owner)->Notify1(&Fesl::ConnectionListener::vf4C, account);
}

// FUNCTION: 0x00434480
void Fesl::ConnectionState8::FUN_00434480(TxnPacket *response, int unused)
{
    if (response->HasError())
    {
        ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        unsigned code = response->GetStatus();
        if (code == 0xa0 || code == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, code);
        NotifyAuthFailed(owner, code);
    }
    else
    {
        LoginCredentials login(data.text04, data.text84, data.textA4, data.encrypted);
        dispatcher->EnterState(7, &login);
    }
}

struct FieldError
{
    char *name;
    int error;
};

// FUNCTION: 0x00434530
void Fesl::ConnectionState10::FUN_00434530(TxnPacket *response, int unused)
{
    if (response->GetStatus() == 0)
    {
        struct
        {
            TxnPacket *volatile saved;
            int data[8];
        } reply;
        reply.saved = response;
        char *version = (char *)reply.data;
        if (!response->GetString("version", version, 32))
            version[0] = 0;
        int len = strlen(reply.saved->data);
        ConnectionSession *current = static_cast<ConnectionStateMachine *>(dispatcher)->session;
        void *text = current->AllocTermsOfService(len);
        if (text)
            reply.saved->GetString("tos", static_cast<char *>(text), len);
        ConnectionStateMachine *ownerCopy = static_cast<ConnectionStateMachine *>(dispatcher);
        char *__restrict destination = ownerCopy->tosVersion;
        strncpy(destination, version, 32);
        ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        ConnectionSession *__restrict session = owner->session;
        char *terms = session->termsOfService;
        if (!terms)
            terms = "";
        NotifyTermsOfServiceReceived(owner, terms);
    }
    else
        switch (record.mode)
        {
        case 0: {
            ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
            unsigned code = response->GetStatus();
            if (code == 0xa0 || code == 0xa3)
                FUN_0041E7E0(0x41434354, 0x45525252, code);
            NotifyAuthFailed(owner, code);
        }
        break;
        case 1: {
            ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
            unsigned code = response->GetStatus();
            if (code == 0xa0 || code == 0xa3)
                FUN_0041E7E0(0x41434354, 0x45525252, code);
            NotifyTermsOfServiceError(owner, code);
        }
        break;
        }
}

// FUNCTION: 0x004346A0
int Fesl::ConnectionState11::FUN_004346A0(TxnPacket *response)
{
    bool dispatch;
    struct
    {
        int error;
        int result;
    } status;
    ErrorContainerReader fields(response);
    int count = 0;
    status.error = 0;
    dispatch = true;
    status.result = 0x15;
    struct Storage
    {
        int names[32];
        char *allocated[32];
        FieldError pairs[32];
    } storage;
    char *names = (char *)storage.names;
    clearText = false;
    while (fields.ReadNext(names, &status.error, 128))
    {
        if (!_stricmp(names, "parentalEmail"))
            clearText = true;
        else if (!_stricmp(names, "dob"))
        {
            if (status.error == 15)
            {
                clearText = true;
                dispatch = false;
                break;
            }
            if (status.error == 16)
            {
                status.result = -165;
                dispatch = false;
                break;
            }
        }
        int len = strlen(names) + 1;
        char *p = (char *)Fesl::Allocator::GetInstance()->vf07_Allocate(len, 2);
        storage.allocated[count] = p;
        char *src = names;
        char *dst = p;
        char ch;
        do
        {
            ch = *src++;
            *dst++ = ch;
        } while (ch);
        storage.pairs[count].name = p;
        storage.pairs[count].error = status.error;
        if (++count >= 32)
            break;
    }
    if (clearText)
    {
        ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        int account = reinterpret_cast<int>(owner->session->account);
        NotifyAccountNeedsParent(owner, account);
    }
    if (dispatch)
    {
        int result = status.result;
        if (result == 0xa0 || result == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, result);
        NotifyLoginFailed(static_cast<ConnectionStateMachine *>(dispatcher), result, count, storage.pairs);
    }
    for (int i = 0; i < count; i++)
        Fesl::Allocator::GetInstance()->vf08_Free(storage.allocated[i], 2);
    return status.result;
}

// FUNCTION: 0x00434880
void Fesl::ConnectionState12::FUN_00434880(Fesl::TxnPacket *result, int unused)
{
    recordTransaction = 0;
    unsigned code = result->GetStatus();
    if (!code)
    {
        dispatcher->EnterState(12, 0);
        return;
    }
    if (code == 0xa0 && record->flag)
    {
        NameActivation activation(record);
        dispatcher->EnterState(13, &activation);
        return;
    }
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    owner->GetListeners()->Notify1(&ConnectionListener::OnPersonaListFailed, code);
}

static __forceinline void NotifyLoginError(Fesl::ConnectionStateMachine *owner, int code)
{
    ListenersOf(owner)->Notify1(&Fesl::ConnectionListener::OnLoginError, code);
}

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
            char buf[128];
            __int64 id;
        } local;
        local.response = response;
        response->GetString("lkey", local.buf, 128);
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

// FUNCTION: 0x00434A70
void Fesl::ConnectionState12::FUN_00434A70(Fesl::TxnPacket *s, int)
{
    valueTransaction = 0;
    unsigned int code = s->GetStatus();
    if (code == 0)
    {
        dispatcher->EnterState(0xc, 0);
        return;
    }
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    if (code == 0xa0 || code == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, code);
    owner->GetListeners()->Notify1(&ConnectionListener::vf34, code);
}

namespace Fesl
{
// Handler 14's state listener: a failed theater connection reports the error; once the connection the hub uses is
// up (status 3), the dispatcher takes over listening to it.
// From src/ThirdParty_Fesl/0x00434AF0_FUN_00434AF0.cpp
// FUNCTION: 0x00434AF0
void Fesl::ConnectionState14::OnStateChange(int value, TransactorImpl *connection, int *error)
{
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!value)
    {
        int code = -201;
        if (error)
            code = *error;
        static_cast<ConnectionStateMachine *>(dispatcher)->ReportError(code, 2, 5, "");
    }
    else if (value == 3 && hub->theaterTransactor == connection)
    {
        pending = true;
        hub->theaterTransactor->stateNotifier->RemoveListener(this);
        ConnectionStateListener *owner = static_cast<ConnectionStateMachine *>(dispatcher);
        TransactorImpl *transactor = hub->theaterTransactor;
        transactor->stateNotifier->AddListener(owner, transactor);
    }
}

} // namespace Fesl

struct LoginNotice
{
    char text[1024];
    char name[64];
};

static __forceinline void NotifyLoginSuccess(Fesl::ListenerList *l, void *notice)
{
    void (Fesl::ConnectionListener::*callback)(void *) = &Fesl::ConnectionListener::OnLoginSuccess;
    void **p = l->entries.begin();
    void **end = l->entries.end();
    ++l->dispatchDepth;
    for (; p != end; ++p)
        if (*p)
            (static_cast<Fesl::ConnectionListener *>(*p)->*callback)(notice);
    if (l->extraEntry)
        (static_cast<Fesl::ConnectionListener *>(l->extraEntry)->*callback)(notice);
    --l->dispatchDepth;
}

Fesl::CriticalSection *FUN_0041E850();

// FUNCTION: 0x00434B90
void Fesl::ConnectionState15::vf0C()
{
    bool ok = true;
    ListenerList *c = DAT_00C1DA20->GetStateListeners();
    unsigned i = 0;
    while (ok && i < c->GetCount())
    {
        ConnectionLifecycleListener *item = static_cast<ConnectionLifecycleListener *>(c->entries[i]);
        int state = item->vf24();
        if (state == 5)
        {
            ConnectionStateMachine *m = static_cast<ConnectionStateMachine *>(dispatcher);
            int x = item->vf2C();
            m->ReportError(x, 2, 5, "");
            return;
        }
        ok = state == 3 || state == 4;
        if (!ok)
            item->vf20(FUN_0041E850()->GetTickCount());
        ++i;
    }
    if (!ok)
        return;
    static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 5;
    dispatcher->EnterState(17, 0);
    char *src = static_cast<ConnectionStateMachine *>(dispatcher)->session->text46C;
    if (*src)
    {
        LoginNotice e;
        char *name = static_cast<ConnectionStateMachine *>(dispatcher)->session->name86C;
        strncpy(e.text, src, 1024);
        if (name)
            strncpy(e.name, name, 64);
        else
            e.name[0] = 0;
        ConnectionStateMachine *m = static_cast<ConnectionStateMachine *>(dispatcher);
        NotifyLoginSuccess(m->overrideListeners ? m->overrideListeners : &m->listeners, &e);
    }
    else
    {
        ListenerList *l = static_cast<ConnectionStateMachine *>(dispatcher)->overrideListeners;
        if (!l)
            l = &static_cast<ConnectionStateMachine *>(dispatcher)->listeners;
        NotifyLoginSuccess(l, 0);
    }
}

static __forceinline void NotifyAccountCreated(Fesl::ConnectionStateMachine *owner, int account)
{
    ListenersOf(owner)->Notify1(&Fesl::ConnectionListener::OnAccountCreated, account);
}

extern const char *g_localeCodes[];

void *FUN_0041E210(size_t);

void __fastcall FUN_004359F0(Fesl::CountryStore *, const Fesl::CountryRecord *, const Fesl::CountryRecord *);

namespace Fesl
{
// FUNCTION: 0x00434D60 Fesl::DefaultConnectionManager::`scalar deleting destructor'

}

// FUNCTION: 0x00434D90
void Fesl::ConnectionState3::OnActivate(const void *unused)
{
    static_cast<ConnectionStateMachine *>(dispatcher)->connectionState = 1;
    bool success = DirtySDK::NetConnConnect(0, 0, 0) >= 0;
    connected = success;
    if (!success)
    {
        connected = success;
        static_cast<ConnectionStateMachine *>(dispatcher)->ReportError(0xffffff37, 2, 5, "");
    }
}

namespace Fesl
{
// FUNCTION: 0x00434DE0
void ConnectionState3::vf0C()
{
    if (connected)
    {
        int status = DirtySDK::NetConnStatus(0x636f6e6e, 0, 0, 0);
        if (status == 0x2b6f6e6c)
        {
            dispatcher->EnterState(6, 0);
            return;
        }
        if ((status & 0xff000000) == 0x2d000000)
        {
            static_cast<ConnectionStateMachine *>(dispatcher)->ReportError(-201, 2, 5, "");
            connected = false;
        }
    }
}

} // namespace Fesl

// FUNCTION: 0x00434E40
void Fesl::PtrVector::Reserve(unsigned count)
{
    int *old = first;
    if (count > static_cast<unsigned>(end - old))
    {
        int *oldLast = last;
        int *storage = count ? static_cast<int *>(allocator.Allocate(count * sizeof(int), 0)) : 0;
        memmove(storage, old, reinterpret_cast<char *>(oldLast) - reinterpret_cast<char *>(old));
        if (first)
            allocator.Free(first, (end - first) * sizeof(int));
        int size = last - first;
        first = storage;
        last = storage + size;
        end = storage + count;
    }
}

static __forceinline int *CopyElements(const int *first, const int *last, int *dest)
{
    ptrdiff_t bytes = reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first);
    return static_cast<int *>(memmove(dest, first, bytes)) + (bytes >> 2);
}

static __forceinline void MoveElementsBackward(const int *first, const int *last, int *dest)
{
    ptrdiff_t count = last - first;
    memmove(dest - count, first, reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first));
}

// FUNCTION: 0x00434ED0
void Fesl::PtrVector::Insert(int *position, const int &value)
{
    int *previousEnd = last;
    if (previousEnd != end)
    {
        const int *source = &value;
        if (source >= position && source < previousEnd)
            source = &value + 1;
        if (previousEnd)
            *previousEnd = previousEnd[-1];
        MoveElementsBackward(position, last - 1, last);
        *position = *source;
        ++last;
    }
    else
    {
        int capacity = previousEnd - first;
        capacity = capacity ? capacity * 2 : 1;
        int *storage = capacity ? static_cast<int *>(allocator.Allocate(capacity * sizeof(int), 0)) : 0;
        int *inserted = CopyElements(first, position, storage);
        if (inserted)
            *inserted = value;
        int *finish = CopyElements(position, last, inserted + 1);
        if (first)
            allocator.Free(first, (end - first) * sizeof(int));
        first = storage;
        last = finish;
        end = storage + capacity;
    }
}

template <>
inline Fesl::CountryStore::Entries::pointer eastl::uninitialized_copy_ptr(Fesl::CountryStore::Entries::pointer first,
                                                                          Fesl::CountryStore::Entries::pointer last,
                                                                          Fesl::CountryStore::Entries::pointer result)
{
    ptrdiff_t bytes = reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first);
    return static_cast<Fesl::CountryStore::Entries::pointer>(memmove(result, first, bytes)) + (bytes >> 2);
}

template <>
inline Fesl::CountryStore::Entries::pointer eastl::copy(Fesl::CountryStore::Entries::pointer first,
                                                        Fesl::CountryStore::Entries::pointer last,
                                                        Fesl::CountryStore::Entries::pointer result)
{
    ptrdiff_t bytes = reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first);
    return static_cast<Fesl::CountryStore::Entries::pointer>(memmove(result, first, bytes)) + (bytes >> 2);
}

template <>
inline Fesl::CountryStore::Entries::pointer eastl::copy_backward(Fesl::CountryStore::Entries::pointer first,
                                                                 Fesl::CountryStore::Entries::pointer last,
                                                                 Fesl::CountryStore::Entries::pointer result)
{
    const ptrdiff_t n = last - first;
    return static_cast<Fesl::CountryStore::Entries::pointer>(
        memmove(result - n, first, (size_t)((const char *)last - (const char *)first)));
}

template <>
void Fesl::CountryStore::Entries::DoInsertValue(Fesl::CountryStore::Entries::iterator position,
                                                const Fesl::CountryStore::Entries::value_type &value)
{
    if (mpEnd != mpCapacity)
    {
        const value_type *pValue = &value;
        if ((pValue >= position) && (pValue < mpEnd))
            ++pValue;
        new (mpEnd) value_type(*(mpEnd - 1));
        eastl::copy_backward(position, mpEnd - 1, mpEnd);
        *position = *pValue;
        ++mpEnd;
    }
    else
    {
        const size_type nPrevSize = size_type(mpEnd - mpBegin);
        const size_type nNewSize = (nPrevSize > 0) ? (2 * nPrevSize) : 1;
        pointer const pNewData =
            nNewSize ? static_cast<pointer>(mAllocator.allocate(nNewSize * sizeof(value_type))) : 0;
        pointer pNewEnd = eastl::uninitialized_copy_ptr(mpBegin, position, pNewData);
        new (pNewEnd) value_type(value);
        pNewEnd = eastl::uninitialized_copy_ptr(position, mpEnd, ++pNewEnd);
        if (mpBegin)
            mAllocator.deallocate(mpBegin, (size_type)(mpCapacity - mpBegin) * sizeof(value_type));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}

template <> inline void Fesl::CountryStore::Entries::push_back(const Fesl::CountryStore::Entries::value_type &value)
{
    if (mpEnd < mpCapacity)
        new (mpEnd++) value_type(value);
    else
        DoInsertValue(mpEnd, value);
}

template <>
inline Fesl::CountryStore::Entries::iterator Fesl::CountryStore::Entries::erase(
    Fesl::CountryStore::Entries::iterator position)
{
    if ((position + 1) < mpEnd)
        eastl::copy(position + 1, mpEnd, position);
    --mpEnd;
    return position;
}

template <>
inline Fesl::TextStore::Strings::pointer eastl::uninitialized_copy_ptr(Fesl::TextStore::Strings::pointer first,
                                                                       Fesl::TextStore::Strings::pointer last,
                                                                       Fesl::TextStore::Strings::pointer result)
{
    ptrdiff_t bytes = reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first);
    return static_cast<Fesl::TextStore::Strings::pointer>(memmove(result, first, bytes)) + (bytes >> 2);
}

template <>
inline Fesl::TextStore::Strings::pointer eastl::copy_backward(Fesl::TextStore::Strings::pointer first,
                                                              Fesl::TextStore::Strings::pointer last,
                                                              Fesl::TextStore::Strings::pointer result)
{
    const ptrdiff_t n = last - first;
    return static_cast<Fesl::TextStore::Strings::pointer>(
        memmove(result - n, first, (size_t)((const char *)last - (const char *)first)));
}

template <>
void Fesl::TextStore::Strings::DoInsertValue(Fesl::TextStore::Strings::iterator position,
                                             const Fesl::TextStore::Strings::value_type &value)
{
    if (mpEnd != mpCapacity)
    {
        const value_type *pValue = &value;
        if ((pValue >= position) && (pValue < mpEnd))
            ++pValue;
        new (mpEnd) value_type(*(mpEnd - 1));
        eastl::copy_backward(position, mpEnd - 1, mpEnd);
        *position = *pValue;
        ++mpEnd;
    }
    else
    {
        const size_type nPrevSize = size_type(mpEnd - mpBegin);
        const size_type nNewSize = (nPrevSize > 0) ? (2 * nPrevSize) : 1;
        pointer const pNewData =
            nNewSize ? static_cast<pointer>(mAllocator.allocate(nNewSize * sizeof(value_type))) : 0;
        pointer pNewEnd = eastl::uninitialized_copy_ptr(mpBegin, position, pNewData);
        new (pNewEnd) value_type(value);
        pNewEnd = eastl::uninitialized_copy_ptr(position, mpEnd, ++pNewEnd);
        if (mpBegin)
            mAllocator.deallocate(mpBegin, (size_type)(mpCapacity - mpBegin) * sizeof(value_type));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}

template <> inline void Fesl::TextStore::Strings::push_back(const Fesl::TextStore::Strings::value_type &value)
{
    if (mpEnd < mpCapacity)
        new (mpEnd++) value_type(value);
    else
        DoInsertValue(mpEnd, value);
}

// Folded pointer-vector reserve instantiations (0x00434E40).
template <> void Fesl::CountryStore::Entries::reserve(Fesl::CountryStore::Entries::size_type n)
{
    pointer old = mpBegin;
    if (n > static_cast<size_type>(mpCapacity - old))
    {
        pointer oldLast = mpEnd;
        pointer storage = n ? static_cast<pointer>(mAllocator.allocate(n * sizeof(value_type))) : 0;
        memmove(storage, old, reinterpret_cast<char *>(oldLast) - reinterpret_cast<char *>(old));
        if (mpBegin)
            mAllocator.deallocate(mpBegin, static_cast<size_type>(mpCapacity - mpBegin) * sizeof(value_type));
        ptrdiff_t size = mpEnd - mpBegin;
        mpBegin = storage;
        mpEnd = storage + size;
        mpCapacity = storage + n;
    }
}

template <> void Fesl::TextStore::Strings::reserve(Fesl::TextStore::Strings::size_type n)
{
    pointer old = mpBegin;
    if (n > static_cast<size_type>(mpCapacity - old))
    {
        pointer oldLast = mpEnd;
        pointer storage = n ? static_cast<pointer>(mAllocator.allocate(n * sizeof(value_type))) : 0;
        memmove(storage, old, reinterpret_cast<char *>(oldLast) - reinterpret_cast<char *>(old));
        if (mpBegin)
            mAllocator.deallocate(mpBegin, static_cast<size_type>(mpCapacity - mpBegin) * sizeof(value_type));
        ptrdiff_t size = mpEnd - mpBegin;
        mpBegin = storage;
        mpEnd = storage + size;
        mpCapacity = storage + n;
    }
}

namespace Fesl
{
// FUNCTION: 0x00434FD0
void DefaultConnectionManager::FUN_00434FD0()
{
    if (DAT_00C1DA20)
    {
        ConnectionStateMachine *dispatcher = static_cast<DefaultConnectionManager *>(DAT_00C1DA20)->dispatcher;
        if (dispatcher)
            dispatcher->EndSession();
        DAT_00C1DA20->vf37();
        delete DAT_00C1DA20;
        DAT_00C1DA20 = 0;
        delete dispatcher;
        NullLogger::GetInstance()->vf20();
    }
}

} // namespace Fesl

// FUNCTION: 0x00435070
Fesl::ConnectionSession::ConnectionSession() : settings(g_localeCodes[0])
{
    void *memory = FUN_0041E210(sizeof(CountryTable));
    countries = memory ? new (memory) CountryTable : 0;
    memory = FUN_0041E210(sizeof(TextList));
    list04 = memory ? new (memory) TextList : 0;
    memory = FUN_0041E210(sizeof(TextList));
    list08 = memory ? new (memory) TextList : 0;
    account = new AccountInfo;
    text46C[0] = 0;
    name86C[0] = 0;
    termsOfService = 0;
}

// FUNCTION: 0x00435150 Fesl::TextList::`scalar deleting destructor'

// FUNCTION: 0x00435190
Fesl::ConnectionStateMachine::ConnectionStateMachine(::ServiceHubImpl *hubArg, unsigned flags)
    : overrideListeners(0), connectionState(0), networkState(0), hub(hubArg), pendingOps(0), closing(0),
      transportConnected(0), authBypassed(0), flags12C(flags), connectionMode(0), keepNetworkUp(0)
{
    text84First = 0;
    void *p = FUN_0041E210(sizeof(ConnectionSession));
    session = p ? new (p) ConnectionSession : 0;
    sessionText[0] = 0;
    tosVersion[0] = 0;
}

// FUNCTION: 0x00435250
Fesl::ConnectionStateMachine::~ConnectionStateMachine()
{
    typedef eastl::hashtable<unsigned, eastl::pair<const unsigned, Fesl::StateHandler *>, eastl::allocator,
                             eastl::use_first<eastl::pair<const unsigned, Fesl::StateHandler *> >,
                             eastl::equal_to<unsigned>, eastl::hash<unsigned>, eastl::mod_range_hashing,
                             eastl::default_ranged_hash, eastl::prime_rehash_policy, false, false, true>
        StateHandlerTable;
    StateHandlerTable *m = reinterpret_cast<StateHandlerTable *>(&table);
    for (StateHandlerTable::iterator it = m->begin(); it != m->end(); ++it)
    {
        if (it->second)
            delete it->second;
    }
    Fesl::ConnectionSession *h = session;
    if (h)
    {
        h->Reset();
        delete h->account;
        delete h->countries;
        delete h->list04;
        delete h->list08;
        FESL::Free(h, 0x930);
    }
}

#pragma pointers_to_members(full_generality, multiple_inheritance)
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

} // namespace Fesl

#pragma pointers_to_members(full_generality, multiple_inheritance)

// Match 0x00433700 (88B) for the ConnectionState8 specialization.
template <>
inline __declspec(noinline) void TransactorImpl::SendRequest<Fesl::ConnectionState8>(
    Fesl::TxnPacket *request, Fesl::ConnectionState8 *receiver,
    void (Fesl::ConnectionState8::*method)(Fesl::TxnPacket *, int), int flags, int timeout)
{
    Fesl::MemberCallback callback;
    callback.receiver = receiver;
    memset(callback.storage.words, 0, sizeof(callback.storage.words));
    unsigned words[4];
    memcpy(words, &method, sizeof(method));
    words[2] = callback.storage.words[2];
    words[3] = callback.storage.words[3];
    callback.dispatch = Fesl::FUN_00431FA0;
    memcpy(callback.storage.words, words, sizeof(words));
    SendWithCallback(request, callback, (void *)flags, timeout);
}

// Builds and schedules a request, or reports a missing argument.
// FUNCTION: 0x00435480
void Fesl::ConnectionState8::vf3C(const char *value)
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

namespace Fesl
{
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

// From src/ThirdParty_Fesl/0x00435610_FUN_00435610.cpp
// FUNCTION: 0x00435610
void Fesl::ConnectionState10::vf4C()
{
    FUN_00435560(record.countryCode);
}

} // namespace Fesl

// FUNCTION: 0x00435620
void Fesl::ConnectionState11::FUN_00435620(TxnPacket *response, int unused)
{
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    pendingRequestId = 0;
    AccountInfo *account = owner->session->account;
    unsigned int result = response->GetStatus();
    if (result == 0)
    {
        LoginCredentials login(account->name, account->password, flag1A);
        dispatcher->EnterState(7, &login);
        return;
    }
    if (result == 0x15)
    {
        result = FUN_004346A0(response);
        if (result == 0x15)
            return;
    }
    owner = static_cast<ConnectionStateMachine *>(dispatcher);
    if (result == 0xa0 || result == 0xa3)
        FUN_0041E7E0(0x41434354, 0x45525252, result);
    NotifyLoginFailed(owner, result);
}

namespace Fesl
{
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

} // namespace Fesl

namespace
{
struct StringRangeInitAccess : eastl::string
{
    using eastl::string::RangeInitialize;
};

} // namespace

// FUNCTION: 0x00435990
void Fesl::CountryStore::Reserve(int count)
{
    Clear();
    if (!entries)
    {
        Entries *p = (Entries *)Fesl::Allocator::GetInstance()->vf07_Allocate(sizeof(Entries), 0);
        entries = p;
        if (p)
            new (p) Entries;
    }
    if (count > 0)
        entries->reserve(count);
}

// FUNCTION: 0x004359F0
void __fastcall FUN_004359F0(Fesl::CountryStore *self, const Fesl::CountryRecord *, const Fesl::CountryRecord *source)
{
    if (!self->entries)
    {
        self->Clear();
        if (!self->entries)
        {
            Fesl::CountryStore::Entries *p =
                static_cast<Fesl::CountryStore::Entries *>(Fesl::Allocator::GetInstance()->vf07_Allocate(16, 0));
            self->entries = p;
            if (p)
            {
                p->mpBegin = 0;
                p->mpEnd = 0;
                p->mpCapacity = 0;
                p->mAllocator.eastl::allocator::allocator("EASTL vector");
            }
        }
    }
    Fesl::CountryTableInterface::Entry *p =
        static_cast<Fesl::CountryTableInterface::Entry *>(Fesl::Allocator::GetInstance()->vf07_Allocate(0x90, 0));
    if (p)
        memset(p, 0, 0x90);
    memcpy(p, source, sizeof(*p));
    self->entries->push_back(p);
}

namespace Fesl
{
// FUNCTION: 0x00435AA0
int DefaultConnectionManager::FUN_00435AA0(::ServiceHubImpl *hub, unsigned flags)
{
    int result = 0;
    if (!DAT_00C1DA20)
    {
        DAT_00C1DA20 = new DefaultConnectionManager(new ConnectionStateMachine(hub, flags));
        if (DAT_00C1DA20)
        {
            DAT_00C1DA20->RegisterStates();
            static_cast<DefaultConnectionManager *>(DAT_00C1DA20)->listeners.extraEntry =
                NullLogger::GetInstance()->vf30();
            result = static_cast<DefaultConnectionManager *>(DAT_00C1DA20)->dispatcher->StartSession();
            if (!result)
            {
                if (DAT_00C1DA20->vf36() < 0)
                    result = -0x73;
                else
                {
                    TitleParametersImpl *parameters = DAT_00C1DA08;
                    if (static_cast<FrameworkParametersImpl *>(parameters->GetFrameworkParameters())->lookup.address !=
                        0)
                    {
                        FrameworkParametersImpl *fp =
                            static_cast<FrameworkParametersImpl *>(parameters->GetFrameworkParameters());
                        DirtySDK::SocketControl(0, 'ladr', fp->lookup.address, 0, 0);
                    }
                    DAT_00C1DA08->Dump("Logging TitleParameters.");
                    TelemetryManagerImpl *telemetry = static_cast<TelemetryManagerImpl *>(DAT_00C1D9E4->managers[7]);
                    if (telemetry)
                        telemetry->ReportSystemInfo();
                }
            }
            if (result != 0)
                FUN_00434FD0();
        }
    }
    NullLogger::GetInstance()->vf1C(result);
    return result;
}

} // namespace Fesl

// FUNCTION: 0x00435C30 Fesl::ConnectionStateMachine::`scalar deleting destructor'
// FUNCTION: 0x00435C60
void Fesl::CountryTable::vf10(const char *code, int destination)
{
    Entry record;
    unsigned index = 0;
    for (unsigned i = 0; i < GetCount(); ++index, ++i)
    {
        Entry *p = GetAt(i);
        if (strcmp(p->code, code) == 0)
        {
            record = *p;
            break;
        }
    }
    if (index < GetCount())
    {
        if (entries && (int)index < (int)entries->size() && (int)index >= 0)
        {
            Entries &v = *entries;
            Entries::iterator it = v.begin() + index;
            Entry *value = *it;
            v.erase(it);
            Fesl::Allocator::GetInstance()->vf08_Free(value, 0);
        }
        if (entries)
        {
            Entry *p = static_cast<Entry *>(Fesl::Allocator::GetInstance()->vf07_Allocate(0x90, 0));
            if (p)
                memset(p, 0, 0x90);
            *p = record;
            entries->insert(entries->mpBegin + destination, p);
        }
    }
}

namespace Fesl
{
// FUNCTION: 0x00435DE0
void ConnectionState7::OnActivate(const void *value)
{
    ConnectionStateMachine *machine = static_cast<ConnectionStateMachine *>(dispatcher);
    pendingRequestId = 0;
    SessionSettings *settings = &machine->session->settings;
    if (!machine->authBypassed)
    {
        if (settings->names.text[0])
        {
            FUN_00435360(0, 0, settings->names.text, 1, machine->tosVersion[0] ? machine->tosVersion : 0);
            return;
        }
        if (settings->mode == 0 || settings->mode == 1)
        {
            FUN_00433F20(-220);
            return;
        }
    }
    const LoginCredentials *login = static_cast<const LoginCredentials *>(value);
    if (!login)
    {
        union {
            void (ConnectionListener::*m)();
            ListenerList::Callback c;
        } cb = {&ConnectionListener::OnConnected};
        machine->GetListeners()->Notify(cb.c);
        return;
    }
    login = login->type == 2 ? login : 0;
    FUN_00435360(login->text04, login->text84, login->textA4, login->encrypted,
                 machine->tosVersion[0] ? machine->tosVersion : 0);
}

// FUNCTION: 0x00435EA0
void ConnectionState7::vf38(const char *nuid, const char *password, const char *info, char encrypted)
{
    FUN_00435360(nuid, password, info, encrypted, 0);
}

} // namespace Fesl

// FUNCTION: 0x00435EC0
void Fesl::ConnectionState9::FUN_00435EC0(TxnPacket *field, int unused)
{
    if (!field->GetStatus())
    {
        CountryListReader list;
        CountryRecord item;
        list.Init(field);
        int count = 0;
        while (list.ReadNext(&item))
            ++count;
        CountryTable *record = static_cast<ConnectionStateMachine *>(dispatcher)->session->countries;
        __assume(record != 0);
        record->Reserve(count);
        list.Reset();
        while (list.ReadNext(&item))
            FUN_004359F0(record, &item, &item);
        static_cast<ConnectionStateMachine *>(dispatcher)
            ->GetListeners()
            ->Notify1(&ConnectionListener::OnCountryListReceived, static_cast<void *>(record));
    }
    else
    {
        ConnectionStateMachine *t = static_cast<ConnectionStateMachine *>(dispatcher);
        unsigned error = field->GetStatus();
        if (error == 0xa0 || error == 0xa3)
            FUN_0041E7E0(0x41434354, 0x45525252, error);
        t->GetListeners()->Notify1(&ConnectionListener::OnTermsOfServiceError, static_cast<int>(error));
    }
}

// From src/ThirdParty_Fesl/0x00435FE0_FUN_00435FE0.cpp
// Filters an optional object pointer, copies it into the embedded CountryActivation,
// then updates the trailing data.
// FUNCTION: 0x00435FE0
void Fesl::ConnectionState10::OnActivate(const void *param)
{
    const CountryActivation *src = static_cast<const CountryActivation *>(param);
    CountryActivation *value;
    if (src != 0)
    {
        unsigned p = (unsigned)src;
        value = (CountryActivation *)(p & ((src->type != 4) - 1));
    }
    else
    {
        value = (CountryActivation *)0;
    }
    record = *value;
    FUN_00435560(record.countryCode);
}

namespace Fesl
{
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

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00436140_FUN_00436140.cpp
// FUNCTION: 0x00436140
void Fesl::ConnectionState12::vf44(const NameRequest *source)
{
    if (recordTransaction == 0)
    {
        return FUN_00435730(source);
    }
}

// From src/ThirdParty_Fesl/0x00436150_FUN_00436150.cpp
// FUNCTION: 0x00436150
void Fesl::ConnectionState12::vf40(const char *text)
{
    FUN_00435840(text);
}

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

// FUNCTION: 0x004361C0
void Fesl::TextStore::Append(const eastl::string *source)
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

// From src/ThirdParty_Fesl/0x00436290_FUN_00436290.cpp
// FUNCTION: 0x00436290
void Fesl::ConnectionManagerImpl::AddConnectionListener(ConnectionListener *listener)
{
    if (listener != 0)
        listeners.Add(listener);
}

// From src/ThirdParty_Fesl/0x004362B0_FUN_004362B0.cpp
// FUNCTION: 0x004362B0
void Fesl::ConnectionManagerImpl::AddStateListener(ConnectionLifecycleListener *listener)
{
    if (listener != 0)
        stateListeners.Add(listener);
}

namespace Fesl
{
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

// From src/ThirdParty_Fesl/0x00436370_FUN_00436370.cpp
// FUNCTION: 0x00436370
void Fesl::ConnectionState9::vf4C()
{
    FUN_004362D0();
}

} // namespace Fesl

// FUNCTION: 0x00436380
void Fesl::ConnectionState11::OnActivate(const void *value)
{
    pendingRequestId = 0;
    clearText = 0;
    const Activation *node = static_cast<const Activation *>(value);
    const Activation *p = node ? (node->type == 5 ? node : 0) : 0;
    ConnectionStateMachine *owner = static_cast<ConnectionStateMachine *>(dispatcher);
    AccountInfo *account = owner->session->account;
    if (p)
    {
        createFlags = p->createFlags;
        if (p->send)
        {
            FUN_00436020(account, p->unknown9);
            return;
        }
    }
    else
    {
        createFlags = 0;
    }
    NotifyAccountCreated(owner, reinterpret_cast<int>(account));
}

namespace Fesl
{
// From src/ThirdParty_Fesl/0x00436400_FUN_00436400.cpp
// FUNCTION: 0x00436400
void Fesl::ConnectionState11::vf34(int account, int flag)
{
    FUN_00436020(reinterpret_cast<const AccountInfo *>(account), flag);
}

} // namespace Fesl

// FUNCTION: 0x00436410
void Fesl::ConnectionState12::FUN_00436410(Fesl::TxnPacket *input, int unused)
{
    PersonaListReader tags;
    tags.Init(input);
    TextList *list = static_cast<ConnectionStateMachine *>(dispatcher)->session->list08;
    unsigned error = input->GetStatus();
    if (error)
    {
        Fesl::Debug::GetInstance()->Printf(0x80, "ConnMgr: Error enumerating Personas (%d)\n", error);
        list->Clear();
    }
    else
    {
        int count = 0;
        int bufferWords[64];
        char *buffer = (char *)bufferWords;
        while (tags.ReadNext(buffer, 256))
            ++count;
        list->Reserve(count);
        tags.Reset();
        while (tags.ReadNext(buffer, 256))
        {
            eastl::string value(buffer);
            list->Append(&value);
        }
    }
    static_cast<ConnectionStateMachine *>(dispatcher)
        ->GetListeners()
        ->Notify1(&ConnectionListener::OnPersonaListReceived, static_cast<void *>(list));
}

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

namespace Fesl
{
// FUNCTION: 0x00436800
void ConnectionState9::OnActivate(const void *value)
{
    ConnectionSession *session = static_cast<ConnectionStateMachine *>(dispatcher)->session;
    *session->account = AccountInfo();
    FUN_004362D0();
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
