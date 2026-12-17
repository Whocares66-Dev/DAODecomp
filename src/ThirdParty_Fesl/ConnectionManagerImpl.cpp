// The original translation unit of the object 0x00431160..0x00436A50 (Fesl connection manager), functions in exe
// order (dev/translation-units.md section 6: one of the library's own objects, after the core object).

// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <EASTL/fixed_vector.h>
#include <EASTL/string.h>
#include <EASTL/vector.h>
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
#include "Fesl/TitleParametersImpl.h"
#include "DirtySDK/NetConn.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/SystemService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/StateHandler.h"
#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/CountryActivation.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/CoreServicesRegistration.h"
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
#include "Fesl/FeslUnknown_004424B0.h"
#include "Fesl/CountryListReader.h"
#include "Fesl/NameListReader.h"
#include "Fesl/PersonaListReader.h"
#include "Fesl/LoginActivation.h"
#include "Fesl/FrameworkParametersImpl.h"
#include "DirtySDK/Socket.h"
#include "Fesl/StateMachine.h"
#include "Fesl/ErrorContainerReader.h"
#include "Fesl/FieldError.h"
#include "Fesl/PersonaLoginReply.h"
#include "Fesl/TermsOfServiceReply.h"
#include "Fesl/ListenerList.h"
#include "ErrorQueue.h"
#include "Fesl/MemberCallback.h"
#include <stddef.h>

extern template eastl::string &eastl::string::assign(const char *, const char *);

Fesl::StateHandler::~StateHandler()
{
}

Fesl::ConnectionManagerImpl *g_feslConnectionManager = 0;

__int64 GetTime64();

using namespace Fesl;

inline ConnectionStateMachine *ConnectionStateHandler::GetConnectionStateMachine() const
{
    return static_cast<ConnectionStateMachine *>(dispatcher);
}

// Folded with vf50 at 0x004322B0.
void ConnectionStateHandler::vf54()
{
    GetConnectionStateMachine()->ReenterState();
}

// FUNCTION: 0x00431160 Fesl::CountryTableInterface::`scalar deleting destructor'
// FUNCTION: 0x004311A0 Fesl::ConnectionManager::`scalar deleting destructor'
// FUNCTION: 0x004311F0
LoginCredentials &LoginCredentials::operator=(const LoginCredentials &other)
{
    const char *src = other.nuid;
    char *dst = nuid;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x80);
    src = other.password;
    dst = password;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x20);
    src = other.encryptedInfo;
    dst = encryptedInfo;
    if (src == 0)
        *dst = 0;
    else
        strncpy(dst, src, 0x400);
    returnEncryptedInfo = other.returnEncryptedInfo;
    return *this;
}

// FUNCTION: 0x00431280
LoginReply::LoginReply(TxnPacket *packet)
{
    reply = packet;
    reply->GetString("lkey", lkey, sizeof(lkey));
    userId = reply->GetNumber64("userId", 0);
    if (!reply->GetString("encryptedLoginInfo", encryptedLoginInfo, sizeof(encryptedLoginInfo)))
        encryptedLoginInfo[0] = 0;
    reply->GetString("nuid", nuid, sizeof(nuid));
}

inline PersonaLoginReply::PersonaLoginReply(TxnPacket *packet) : reply(packet)
{
    reply->GetString("lkey", lkey, sizeof(lkey));
    userId = reply->GetNumber64("userId", 0);
}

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
    globalOptin = 0;
    thirdPartyOptin = 0;
    name[0] = 0;
    password[0] = 0;
    parentalEmail[0] = 0;
    country[0] = 0;
    language[0] = 0;
    zipCode[0] = 0;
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
                               const char *newZipCode, const char *newCountry, const char *newParentalEmail,
                               bool newGlobalOptin, bool newThirdPartyOptin)
{
    globalOptin = newGlobalOptin;
    thirdPartyOptin = newThirdPartyOptin;
    name[0] = 0;
    password[0] = 0;
    parentalEmail[0] = 0;
    country[0] = 0;
    language[0] = 0;
    zipCode[0] = 0;
    if (newName)
        strncpy(name, newName, sizeof(name));
    if (newPassword)
        strncpy(password, newPassword, sizeof(password));
    if (newParentalEmail)
        strncpy(parentalEmail, newParentalEmail, sizeof(parentalEmail));
    if (newCountry)
        strncpy(country, newCountry, sizeof(country));
    if (newBirthDate)
        birthDate = *newBirthDate;
    if (newZipCode)
        strncpy(zipCode, newZipCode, sizeof(zipCode));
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

static void CopyText(char *destination, const char *source, size_t size)
{
    if (!source)
        *destination = 0;
    else
        strncpy(destination, source, size);
}

// Copies a bounded string, or empties the field when there is none. The constructor selects each destination
// through the null test, as the original did.
static void CopyTextIfSet(char *destination, const char *source, unsigned size)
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
    CopyText(parentalEmail, other.parentalEmail, sizeof(parentalEmail));
    CopyText(country, other.country, sizeof(country));
    CopyText(language, other.language, sizeof(language));
    birthDate.SetDate(other.birthDate.month, other.birthDate.day, other.birthDate.year);
    CopyText(zipCode, other.zipCode, sizeof(zipCode));
    globalOptin = other.globalOptin;
    thirdPartyOptin = other.thirdPartyOptin;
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

template <class T> static inline T *AllocateStorage(unsigned count = 1, int flags = 0)
{
    return static_cast<T *>(Allocator::GetInstance()->vf07_Allocate(count * sizeof(T), flags));
}

// Frees existing strings and copies up to four input strings.
// FUNCTION: 0x00431710
void NameRequest::SetStrings(const char *const *source, int count)
{
    if (stringCount > 0)
    {
        for (int i = 0; i < stringCount; ++i)
            Allocator::GetInstance()->vf08_Free(strings[i], 0);
        Allocator::GetInstance()->vf08_Free(strings, 2);
        strings = 0;
        stringCount = 0;
    }
    if (count > 0)
    {
        if (count > 4)
            count = 4;
        strings = AllocateStorage<char *>(count);
        for (int i = 0; i < count; ++i)
        {
            const char *text = source[i];
            char *copy;
            if (!text)
                copy = 0;
            else
            {
                unsigned len = strlen(text);
                copy = AllocateStorage<char>(len + 1);
                strcpy(copy, text);
            }
            strings[i] = copy;
        }
        stringCount = count;
    }
}

void NameRequest::CopyFrom(const NameRequest *source)
{
    if (!source)
        name[0] = 0;
    else
        strncpy(name, source->name, sizeof(name));
    flag = source->flag;
    SetStrings(source->strings, source->stringCount);
}

NameRequest::NameRequest(const NameRequest *source) : strings(0), stringCount(0), flag(0)
{
    CopyFrom(source);
}

ConnectionState12::~ConnectionState12()
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

ConnectionState13::~ConnectionState13()
{
    if (record)
    {
        record->SetStrings(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

// FUNCTION: 0x00431810
unsigned ConnectionManagerImpl::vf05()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner == 0)
        return 0;
    return owner->connectionMode;
}

// FUNCTION: 0x00431820
int ConnectionManagerImpl::GetConnectionState() const
{
    if (dispatcher != 0)
    {
        return dispatcher->connectionState;
    }
    return 0;
}

// FUNCTION: 0x00431830
int ConnectionManagerImpl::vf03()
{
    if (dispatcher != 0)
    {
        return dispatcher->networkState;
    }
    return 0;
}

// FUNCTION: 0x00431840
char *ConnectionManagerImpl::vf26()
{
    if (dispatcher != 0)
    {
        return dispatcher->personaLkey;
    }
    return 0;
}

// FUNCTION: 0x00431850
SessionSettings *ConnectionManagerImpl::GetSessionSettings()
{
    if (dispatcher != 0)
    {
        return &dispatcher->session->settings;
    }
    return 0;
}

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
    __int64 now = GetTime64();
    serverTime.SetFromTime64(serverTimeOffset + now);
    return &serverTime;
}

// FUNCTION: 0x004318B0
Fesl::FeslDateTime *Fesl::ConnectionManagerImpl::GetLocalServerTime()
{
    __time64_t now = _time64(0);
    tm utc = *_gmtime64(&now);
    __time64_t local = _mktime64(&utc);
    int offset = static_cast<int>(_difftime64(local, now));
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
    now.SetFromTime64(GetTime64());
    serverTimeOffset = time->ToTime64() - now.ToTime64();
}

// FUNCTION: 0x004319A0
void Fesl::ConnectionManagerImpl::SetServerTimeFields(int month, int day, int year, int hour, int minute, int second)
{
    FeslDateTime date;
    date.SetDateTime(month, (signed char)day, (short)year, (unsigned char)hour, (unsigned char)minute,
                     (unsigned char)second);
    serverTimeOffset = date.ToTime64() - GetTime64();
}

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

static inline UserManagerImpl *GetUserManager(ServiceHubImpl *hub)
{
    return static_cast<UserManagerImpl *>(hub->GetManager5());
}

// FUNCTION: 0x00431A30
void Fesl::ConnectionStateMachine::SetAccountSession(const char *text, const char *name, __int64 id)
{
    char *dst = personaLkey;
    if (!text)
        *dst = 0;
    else
        strncpy(dst, text, 0x80);
    UserKey key(0, 0);
    ServiceHubImpl *hub = g_feslServiceHub;
    GetUserManager(hub)->UpdateUserInfo(&key, id, name);
}

// FUNCTION: 0x00431AA0
void ConnectionStateMachine::EnterState(unsigned key, const void *arg)
{
    StateMachine::EnterState(key, arg);
}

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

// Whether someone born on the given date is old enough for the country's
// first age limit, by the server's local date.
// FUNCTION: 0x00431BC0
bool CountryTable::vf08(const char *code, int day, int month, int year)
{
    Entry *item = FindByCode(code);
    if (!item)
        return false;
    int threshold = item->minimumAge;
    FeslDateTime *date = GetConnectionManager()->GetLocalServerTime();
    int years = date->year - year;
    int months = date->month - month;
    if (years < threshold)
        return false;
    return (years != threshold || (months >= 0 && (months != 0 || date->day - day >= 0))) ? true : false;
}

// FUNCTION: 0x00431C20
bool Fesl::CountryTable::vf0C(const char *code, int day, int month, int year)
{
    Entry *entry = FindByCode(code);
    if (!entry)
        return false;
    int threshold = entry->minimumAge2;
    FeslDateTime *date = GetConnectionManager()->GetLocalServerTime();
    int years = date->year - year;
    int months = date->month - month;
    if (years < threshold)
        return false;
    return (years != threshold || (months >= 0 && (months != 0 || date->day - day >= 0))) ? true : false;
}

namespace Fesl
{
// FUNCTION: 0x00431C80
void ConnectionState1::OnActivate(const void *arg)
{
    g_feslTitleParameters->GetSubobject1D8()->InitializeServices();
    dispatcher->EnterState(3, arg);
}

// FUNCTION: 0x00431CB0
void ConnectionState2::OnActivate(const void *)
{
    g_feslTitleParameters->GetSubobject1D8()->InitializeServices();
    dispatcher->EnterState(4, 0);
}

// FUNCTION: 0x00431CE0
void ConnectionState6::OnActivate(const void *arg)
{
    GetConnectionStateMachine()->connectionState = 2;
    ConnectionStateMachine *machine = GetConnectionStateMachine();
    ConnectionStateListener *listener = machine;
    TransactorImpl *connection = GetConnectionStateMachine()->hub->feslTransactor;
    connection->stateNotifier->AddListener(listener, connection);
    GetConnectionStateMachine()->hub->ConnectFesl();
}

// Calls the global interface, then sends values 7 and 0 to the interface at
// offset 4.
// FUNCTION: 0x00431D30
void Fesl::ConnectionState6::vf20()
{
    g_feslConnectionManager->vf38();
    dispatcher->EnterState(7, 0);
}

// FUNCTION: 0x00431D60
void ConnectionState7::vf10()
{
    dispatcher->EnterState(9, 0);
}

} // namespace Fesl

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
// FUNCTION: 0x00431DF0
void Fesl::ConnectionState10::OnDeactivate(unsigned nextKey)
{
    ConnectionSession *session = GetConnectionStateMachine()->session;
    if (session->termsOfService != 0)
    {
        Allocator::GetInstance()->vf08_Free(session->termsOfService, 0);
        session->termsOfService = 0;
    }
}

// FUNCTION: 0x00431E30
void ConnectionState8::vf50()
{
    dispatcher->EnterState(7, 0);
}

// FUNCTION: 0x00431E40
void ConnectionState13::vf50()
{
    dispatcher->EnterState(0xc, 0);
}

// Handler 14: once the theater connection exists, listens for its state and starts the lookup; otherwise waits.
// FUNCTION: 0x00431E50
void ConnectionState14::OnActivate(const void *arg)
{
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    ServiceHubImpl *hub = g_feslServiceHub;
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

// FUNCTION: 0x00431EA0
void ConnectionState14::vf0C()
{
    if (pending)
    {
        dispatcher->EnterState(15, 0);
    }
}

// FUNCTION: 0x00431EC0
void Fesl::ConnectionState17::vf18()
{
    dispatcher->EnterState(4, 0);
}

// FUNCTION: 0x00431ED0
void Fesl::ConnectionState16::vf1C()
{
    GetConnectionStateMachine()->authBypassed = true;
    dispatcher->EnterState(7, 0);
}

// FUNCTION: 0x00431EF0
void Fesl::ConnectionState0::vf14()
{
    dispatcher->EnterState(1, 0);
}

// FUNCTION: 0x00431F00
void Fesl::ConnectionState0::vf18()
{
    dispatcher->EnterState(2, 0);
}

// Starts DirtySDK networking unless the dispatcher keeps it up (flag bit 0) or NetConn is already open.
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
// FUNCTION: 0x00431F70
void Fesl::ConnectionState4::OnActivate(const void *arg)
{
    if (GetConnectionStateMachine()->connectionState != 5)
        DirtySDK::NetConnConnect(0, 0, 0);
    dispatcher->EnterState(5, 0);
}

} // namespace Fesl

// Invokes the callback with its receiver adjusted by the stored offset.
// FUNCTION: 0x00431FA0
void __cdecl Fesl::FUN_00431FA0(MemberCallback *volatile callback, int status, int value)
{
    MemberCallback *data = callback;
    data->storage.method(static_cast<char *>(data->receiver) + data->storage.words[1], status, value);
}

// FUNCTION: 0x004320C0
Fesl::LoginCredentials::LoginCredentials(const char *a, const char *b, const char *c, char flag)
{
    type = 2;
    CopyTextIfSet(a ? nuid : nuid, a, sizeof(nuid));
    CopyTextIfSet(b ? password : password, b, sizeof(password));
    CopyTextIfSet(c ? encryptedInfo : encryptedInfo, c, sizeof(encryptedInfo));
    returnEncryptedInfo = flag;
}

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
    countryCode[0] = 0;
    this->mode = mode;
    this->optInFlag = optInFlag;
    this->countryFlags = countryFlags;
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
    GetConnectionStateMachine()->ReenterState();
}

// Constructing the states emits their scalar deleting destructors here (the 0x10-byte states share 0x004322C0,
// the 0x14-byte ones 0x00432DF0).
// FUNCTION: 0x004322C0 Fesl::ConnectionState0::`scalar deleting destructor'
ConnectionState0::ConnectionState0(StateMachine *owner) : ConnectionStateHandler(owner)
{
}

} // namespace Fesl

// FUNCTION: 0x004322F0
Fesl::SessionSettings::SessionSettings(const char *locale, int mode, int flags, const SessionNames *names)
{
    this->mode = mode;
    this->flags = flags;
    SessionNames &sessionNames = this->names;
    sessionNames.text[0] = 0;
    sessionNames.shortText[0] = 0;
    enabled = 0;
    flag449 = 0;
    if (names)
        this->names = *names;
    char *dst = this->locale;
    *dst = 0;
    if (!locale)
    {
        *dst = 0;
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
        stateListeners.Notify1(&ConnectionLifecycleListener::vf08, value);
    }
}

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

// Forwards to slot 7 of the dispatcher's active handler.
// FUNCTION: 0x00432490
void ConnectionManagerImpl::vf08()
{
    ConnectionStateMachine *p = dispatcher;
    if (p != 0)
        p->activeHandler->vf1C();
}

// FUNCTION: 0x004324B0
void Fesl::ConnectionManagerImpl::vf12()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf24();
}

// FUNCTION: 0x004324D0
void ConnectionManagerImpl::vf13(const AccountInfo *account, int flag)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf34(account, flag);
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

// FUNCTION: 0x00432550
void Fesl::ConnectionManagerImpl::vf17(bool value)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner != 0)
        owner->activeHandler->vf2C(value);
}

// FUNCTION: 0x00432570
void Fesl::ConnectionManagerImpl::vf18()
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf30();
}

// FUNCTION: 0x00432590
void ConnectionManagerImpl::vf20(const char *nuid, const char *password, char encrypted)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf38(nuid, password, 0, encrypted);
}

// FUNCTION: 0x004325C0
void Fesl::ConnectionManagerImpl::vf19(const char *info)
{
    ConnectionStateMachine *owner = dispatcher;
    if (owner)
        owner->activeHandler->vf38(0, 0, info, 0);
}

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
        termsOfService = AllocateStorage<char>(size);
    return termsOfService;
}

// Reports the error and tells the listeners which step failed.
// FUNCTION: 0x00432700
void ConnectionStateMachine::NotifyOperationError(int op, int error)
{
    if (error == 0xa0 || error == 0xa3)
        SubmitTelemetryIntEvent(0x41434354, 0x45525252, error);
    if (op == 2)
    {
        GetListeners()->Notify1(&ConnectionListener::OnDisconnected, error);
        return;
    }
    if (op == 3)
    {
        GetListeners()->Notify1(&ConnectionListener::vf18, error);
        return;
    }
    if (op == 4)
    {
        GetListeners()->Notify1(&ConnectionListener::OnConnectionLost, error);
        return;
    }
    if (op == 5)
    {
        GetListeners()->Notify1(&ConnectionListener::OnTermsOfServiceError, error);
        return;
    }
    if (op == 6)
    {
        GetListeners()->Notify3(&ConnectionListener::OnLoginFailed, error, 0, 0);
        return;
    }
    if (op == 7)
    {
        GetListeners()->Notify3(&ConnectionListener::OnAuthFailed, error, 0, 0);
        return;
    }
    if (op == 8)
    {
        GetListeners()->Notify1(&ConnectionListener::OnPersonaListFailed, error);
        return;
    }
    if (op == 9)
    {
        GetListeners()->Notify1(&ConnectionListener::OnLoginError, error);
        return;
    }
    if (op == 10)
    {
        GetListeners()->Notify1(&ConnectionListener::vf34, error);
    }
}

namespace Fesl
{
// FUNCTION: 0x00432860 Fesl::ConnectionState7::`scalar deleting destructor'
ConnectionState7::ConnectionState7(StateMachine *owner) : ConnectionStateHandler(owner), pendingRequestId(0)
{
}

// FUNCTION: 0x00432890 Fesl::ConnectionState8::`scalar deleting destructor'
ConnectionState8::ConnectionState8(StateMachine *owner) : ConnectionStateHandler(owner), type(3)
{
}

// FUNCTION: 0x004328C0
void ConnectionState9::vf28(const char *countryCode)
{
    AccountInfo *account = GetConnectionStateMachine()->session->account;
    char *country = account->country;
    if (!countryCode)
        *country = 0;
    else
        strncpy(country, countryCode, 4);
    CountryTable *countries = GetConnectionStateMachine()->session->countries;
    for (unsigned i = 0; i < countries->GetCount(); ++i)
    {
        CountryTableInterface::Entry *entry = countries->GetAt(i);
        if (strcmp(countryCode, entry->code) == 0)
        {
            account->globalOptin = entry->defaultOptIn;
            break;
        }
    }
    CountryActivation record(1, countryCode);
    dispatcher->EnterState(10, &record);
}

// FUNCTION: 0x00432A00
ConnectionState10::ConnectionState10(StateMachine *owner) : ConnectionStateHandler(owner)
{
}

} // namespace Fesl

// Dispatches an event or invokes the virtual handler based on the argument and
// state.
// FUNCTION: 0x00432A90
void Fesl::ConnectionState10::vf2C(bool value)
{
    if (value)
    {
        if (record.mode == 1)
        {
            ConnectionState11::Activation event;
            event.createFlags = 0;
            event.send = false;
            event.unknown9 = false;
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

// Dispatches a callback with the current value when enabled.
// FUNCTION: 0x00432B00
void Fesl::ConnectionState10::vf50()
{
    if (record.optInFlag)
    {
        ConnectionState18::Activation data;
        data.action = record.countryFlags;
        data.reopenFlag = 1;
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
ConnectionState11::ConnectionState11(StateMachine *owner) : ConnectionStateHandler(owner)
{
    pendingRequestId = 0;
    createFlags = 0;
    clearText = false;
    reportError = false;
    error = 0;
    returnEncryptedInfo = 0;
}

// Clears the pending account text, enters the error state, or enters state 7.
// FUNCTION: 0x00432B80
void ConnectionState11::vf50()
{
    if (clearText)
    {
        strncpy(GetConnectionStateMachine()->session->account->parentalEmail, "", 128);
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
// FUNCTION: 0x00432C10
void ConnectionState11::vf4C()
{
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    AccountInfo *account = owner->session->account;
    if (clearText != 0)
    {
        owner->GetListeners()->Notify1(&ConnectionListener::vf4C, account);
    }
    else
    {
        owner->GetListeners()->Notify1(&ConnectionListener::OnAccountCreated, account);
    }
}

namespace Fesl
{
// Tells the connection listeners about the persona list.
// FUNCTION: 0x00432C50
void ConnectionState12::vf4C()
{
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    TextList *personas = owner->session->personas;
    owner->GetListeners()->Notify1(&ConnectionListener::OnPersonaListReceived, personas);
}

} // namespace Fesl

// Passes the session's first string list and the record to the listeners (slot 23).
// FUNCTION: 0x00432C70
void ConnectionState13::vf4C()
{
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    TextList *list = owner->session->names;
    (owner->GetListeners())->Notify2(&ConnectionListener::OnPersonaNameSuggested, list, record);
}

namespace Fesl
{
// FUNCTION: 0x00432CA0 Fesl::ConnectionState14::`scalar deleting destructor'
inline ConnectionState14::ConnectionState14(StateMachine *owner) : ConnectionStateHandler(owner)
{
    pending = false;
}

// FUNCTION: 0x00432CE0 Fesl::ConnectionState16::`scalar deleting destructor'
ConnectionState16::ConnectionState16(StateMachine *owner) : ConnectionStateHandler(owner)
{
    reason = 0;
    pending = false;
}

// The first word of each activation selects the payload carried through StateHandler::OnActivate.
template <class T, int expectedType> static inline const T *GetActivation(const void *value)
{
    const T *input = static_cast<const T *>(value);
    return input ? (input->type == expectedType ? input : 0) : 0;
}

// FUNCTION: 0x00432D10
void ConnectionState16::OnActivate(const void *value)
{
    GetConnectionStateMachine()->connectionState = 3;
    pending = true;
    const Activation *a = GetActivation<Activation, 1>(value);
    if (value)
        reason = a->reason;
    else
        reason = 0;
}

// FUNCTION: 0x00432D50 Fesl::ConnectionState18::`scalar deleting destructor'
ConnectionState18::ConnectionState18(StateMachine *owner) : ConnectionStateHandler(owner)
{
    active = false;
}

// Copies a type-0 activation or clears the record.
// FUNCTION: 0x00432D80
inline void ConnectionState18::OnActivate(const void *value)
{
    if (value)
    {
        const Activation *src = GetActivation<Activation, 0>(value);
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
ConnectionState3::ConnectionState3(StateMachine *owner) : ConnectionStateHandler(owner)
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
// FUNCTION: 0x00433210 Fesl::ListenerList::Notify<Fesl::ConnectionListener>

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

// Searches the listener list and clears the matching entry.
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

static inline ConnectionLifecycleListener *GetStateListener(ListenerList *list, unsigned index)
{
    return static_cast<ConnectionLifecycleListener *>(list->entries[index]);
}

// FUNCTION: 0x00433370
int Fesl::ConnectionStateMachine::StartSession()
{
    g_feslTitleParameters->GetSubobject1D8()->InitializeInitTimeServices();
    ListenerList *list = g_feslConnectionManager->GetStateListeners();
    list->Notify(&ConnectionLifecycleListener::vf04);
    for (unsigned i = 0; i < list->GetCount(); ++i)
    {
        ConnectionLifecycleListener *listener = GetStateListener(list, i);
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
    GetConnectionStateMachine()->GetListeners()->Notify(&ConnectionListener::OnConnected);
}

// FUNCTION: 0x00433420
void ConnectionState8::OnActivate(const void *value)
{
    data = GetActivation<LoginActivation, 3>(value)->data;
    GetConnectionStateMachine()->GetListeners()->Notify(&ConnectionListener::vf50);
}

// Dispatches slot 20 to the active connection listeners.
// FUNCTION: 0x00433470
void Fesl::ConnectionState8::vf4C()
{
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    owner->GetListeners()->Notify(&ConnectionListener::vf50);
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

// FUNCTION: 0x00433580
void ConnectionState15::OnActivate(const void *arg)
{
    g_feslConnectionManager->GetStateListeners()->Notify(&ConnectionLifecycleListener::vf10);
}

// FUNCTION: 0x004335A0
void ConnectionState16::vf0C()
{
    if (pending != 0)
    {
        ConnectionStateMachine *owner = GetConnectionStateMachine();
        owner->GetListeners()->Notify(&ConnectionListener::OnAuthNotReady);
        pending = 0;
    }
}

// FUNCTION: 0x004335D0
void ConnectionState18::vf0C()
{
    if (active && GetConnectionStateMachine()->pendingOps <= 0)
    {
        g_feslConnectionManager->GetStateListeners()->Notify(&ConnectionLifecycleListener::vf18);
        ConnectionStateMachine *machine = GetConnectionStateMachine();
        if (machine->connectionState || machine->networkState)
        {
            g_feslConnectionManager->vf39();
            GetConnectionStateMachine()->hub->DisconnectFesl();
            GetConnectionStateMachine()->connectionState = 0;
            GetConnectionStateMachine()->networkState = 0;
        }
        if (!GetConnectionStateMachine()->keepNetworkUp)
            DirtySDK::NetConnDisconnect();
        g_feslTitleParameters->GetSubobject1D8()->ShutdownConnectTimeServices();
        if (!activation.action)
        {
            if (!activation.operation)
            {
                GetConnectionStateMachine()->GetListeners()->Notify(&ConnectionListener::OnConnectionClosed);
            }
            else
                GetConnectionStateMachine()->NotifyOperationError(activation.operation, activation.errorCode);
        }
        GetConnectionStateMachine()->tosVersion[0] = 0;
        GetConnectionStateMachine()->closing = false;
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
// Frees the session's country entries.
// FUNCTION: 0x00433870
void ConnectionState9::OnDeactivate(unsigned)
{
    GetConnectionStateMachine()->session->countries->Clear();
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

// FUNCTION: 0x00433970
ConnectionManagerImpl::ConnectionManagerImpl(ConnectionStateMachine *owner) : dispatcher(owner)
{
    if (dispatcher != 0)
    {
        dispatcher->overrideListeners = &listeners;
    }
}

// FUNCTION: 0x004339E0
__int64 ConnectionManagerImpl::vf30()
{
    return serverTimeOffset;
}

// Clears the dispatcher's listener override, then destroys the two listener lists and the two date-times.
// FUNCTION: 0x004339F0
Fesl::ConnectionManagerImpl::~ConnectionManagerImpl()
{
    if (dispatcher)
        dispatcher->overrideListeners = 0;
}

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
    names->Clear();
    personas->Clear();
    if (termsOfService != 0)
    {
        Fesl::Allocator::GetInstance()->vf08_Free(termsOfService, 0);
        termsOfService = 0;
    }
    encryptedLoginInfo[0] = 0;
    personaName[0] = 0;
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

// Records an error and notifies the receiver.
// FUNCTION: 0x00433B10
void Fesl::ConnectionStateMachine::ReportError(int error, int severity, int category, const char *message)
{
    if (!closing)
    {
        closing = true;
        SystemService *system = g_feslServiceHub->GetService6();
        if (system)
        {
            char buffer[256];
            buffer[0] = 0;
            memset(buffer + 1, 0, 255);
            TxnPacket request(buffer, 256);
            char text[128];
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
        ConnectionState18::Activation event;
        event.errorCode = error;
        personaLkeyFirst = 0;
        event.type = 0;
        event.operation = severity;
        event.action = 0;
        event.reopenFlag = 0;
        EnterState(0x12, &event);
        session->Reset();
        authBypassed = 0;
    }
}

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
    GetConnectionStateMachine()->session->personas->Clear();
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
    GetConnectionStateMachine()->session->names->Clear();
}

} // namespace Fesl

// FUNCTION: 0x00433DE0 Fesl::ConnectionManagerImpl::`scalar deleting destructor'

// Reports a category and message through the dispatcher with no error code.
// FUNCTION: 0x00433E10
void ConnectionManagerImpl::vf24(int category, const char *message)
{
    if (dispatcher)
        dispatcher->ReportError(0, 0, category, message);
}

// FUNCTION: 0x00433E30
void ConnectionManagerImpl::ReportError(int error, int severity, int category, const char *message)
{
    if (dispatcher)
        dispatcher->ReportError(error, severity, category, message);
}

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

// FUNCTION: 0x00433E60
const char *TextList::GetAt(unsigned index)
{
    return (*strings)[index]->c_str();
}

// Frees the entries (0x00433800), restores the interface table 0x00AE4B64 and
// frees the list with FESL::Free (emitted by ConnectionSession::ConnectionSession).
// FUNCTION: 0x00433E80 Fesl::CountryTable::`scalar deleting destructor'

// Ends the session when one is active, then tells the state listeners (slot 7) and resets the title's subobject.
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
    g_feslConnectionManager->GetStateListeners()->Notify(&ConnectionLifecycleListener::vf1C);
    g_feslTitleParameters->GetSubobject1D8()->ShutdownInitTimeServices();
}

// Unless authentication was bypassed, mode 1 enters state 16 and mode 0 reports an error.
// FUNCTION: 0x00433F20
bool ConnectionStateHandler::FUN_00433F20(int status)
{
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    const volatile SessionSettings &settings = owner->session->settings;
    const int mode = settings.mode;
    if ((mode == 0 || mode == 1) && !owner->authBypassed)
    {
        if (mode == 1)
        {
            ConnectionState16::Activation activation = {mode, status};
            owner->EnterState(16, &activation);
            return true;
        }
        owner->ReportError(-220, 2, 5, "");
        return true;
    }
    return false;
}

// Reads fields, reports a result, and frees the copied field names.
// FUNCTION: 0x00433F90
int Fesl::ConnectionStateHandler::CompleteLogin(Fesl::TxnPacket *input)
{
    int count;
    int value;
    ErrorContainerReader fields(input);
    count = 0;
    value = 0;
    char buffer[128];
    char *name = buffer;
    char *names[32];
    Fesl::FieldError pairs[32];
    while (fields.ReadNext(name, &value, 128))
    {
        int length = strlen(name);
        char *copy = AllocateStorage<char>(length + 1, 2);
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
        pairs[count].error = value;
        if (++count >= 32)
            break;
    }
    unsigned code = input->GetStatus();
    if (code == 0xa0 || code == 0xa3)
        SubmitTelemetryIntEvent(0x41434354, 0x45525252, code);
    Fesl::ConnectionStateMachine *machine = GetConnectionStateMachine();
    Fesl::ListenerList *target = machine->GetListeners();
    target->Notify3(&Fesl::ConnectionListener::OnAuthFailed, input->GetStatus(), count, pairs);
    for (int i = 0; i < count; ++i)
        Fesl::Allocator::GetInstance()->vf08_Free(names[i], 2);
    return 0x15;
}

static inline void DispatchConnectionEvent(void *entry, void (Fesl::ConnectionListener::*callback)())
{
    if (Fesl::ConnectionListener *listener = static_cast<Fesl::ConnectionListener *>(entry))
        (listener->*callback)();
}

static inline void NotifyConnectionReady(Fesl::ListenerList *list)
{
    void (Fesl::ConnectionListener::*callback)() = &Fesl::ConnectionListener::vf08;
    void **entry = list->entries.begin();
    void **end = list->entries.end();
    ++list->dispatchDepth;
    for (; entry != end; ++entry)
        DispatchConnectionEvent(*entry, callback);
    DispatchConnectionEvent(list->extraEntry, callback);
    --list->dispatchDepth;
}

// FUNCTION: 0x004340E0
void Fesl::ConnectionState5::OnActivate(const void *unused)
{
    GetConnectionStateMachine()->networkState = 1;
    g_feslConnectionManager->GetStateListeners()->Notify(&ConnectionLifecycleListener::vf14);
    ListenerList *list = g_feslConnectionManager->GetStateListeners();
    bool ok = true;
    for (unsigned i = 0; ok && i < list->GetCount(); ++i)
    {
        ConnectionLifecycleListener *p = GetStateListener(list, i);
        int state = p->vf28();
        if (state == 5)
        {
            ConnectionStateMachine *target = GetConnectionStateMachine();
            int value = p->vf30();
            target->ReportError(value, 3, 5, "");
            return;
        }
        ok = state == 0 || state == 3;
    }
    if (ok)
    {
        GetConnectionStateMachine()->networkState = 2;
        NotifyConnectionReady(GetConnectionStateMachine()->GetListeners());
        dispatcher->EnterState(0x11, 0);
    }
}

ServiceHubImpl *GetServiceHub();

// FUNCTION: 0x004341F0
void Fesl::ConnectionState7::HandleNuLoginResponse(TxnPacket *input, int unused)
{
    pendingRequestId = 0;
    const SessionSettings &settings = GetConnectionStateMachine()->session->settings;
    if (input->GetStatus() == 0)
    {
        LoginReply msg(input);
        const char *encryptedLoginInfo = msg.encryptedLoginInfo;
        CopyText(GetConnectionStateMachine()->session->encryptedLoginInfo, encryptedLoginInfo,
                 sizeof(msg.encryptedLoginInfo));
        UserManagerImpl *users = GetUserManager(GetServiceHub());
        users->SetCurrentUser(msg.nuid, msg.userId);
        const char *loginKey = msg.lkey;
        CopyText(GetConnectionStateMachine()->sessionText, loginKey, sizeof(msg.lkey));
        if (!GetConnectionStateMachine()->authBypassed)
        {
            if (settings.names.shortText[0])
            {
                ConnectionState12::Activation activation(2);
                CopyText(activation.name, settings.names.shortText, sizeof(activation.name));
                dispatcher->EnterState(12, &activation);
                return;
            }
            if (settings.mode == 0 || settings.mode == 1)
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
        LoginActivation out(data.nuid, data.password, data.encryptedInfo, data.returnEncryptedInfo);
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
        ConnectionStateMachine *t = GetConnectionStateMachine();
        int code = input->GetStatus();
        if (code == 160 || code == 163)
            SubmitTelemetryIntEvent(0x41434354, 0x45525252, code);
        ListenerList *p = t->GetListeners();
        p->Notify3(&ConnectionListener::OnAuthFailed, code, 0, 0);
    }
}

static void NotifyAuthFailed(Fesl::ConnectionStateMachine *owner, int code)
{
    owner->GetListeners()->Notify3(&Fesl::ConnectionListener::OnAuthFailed, code, 0, 0);
}

static void NotifyLoginFailed(Fesl::ConnectionStateMachine *owner, int code, int count = 0,
                              const Fesl::FieldError *errors = 0)
{
    owner->GetListeners()->Notify3(&Fesl::ConnectionListener::OnLoginFailed, code, count, errors);
}

// FUNCTION: 0x00434480
void Fesl::ConnectionState8::HandleNuEntitleGameResponse(TxnPacket *response, int unused)
{
    if (response->HasError())
    {
        ConnectionStateMachine *owner = GetConnectionStateMachine();
        unsigned code = response->GetStatus();
        if (code == 0xa0 || code == 0xa3)
            SubmitTelemetryIntEvent(0x41434354, 0x45525252, code);
        NotifyAuthFailed(owner, code);
    }
    else
    {
        LoginCredentials login(data.nuid, data.password, data.encryptedInfo, data.returnEncryptedInfo);
        dispatcher->EnterState(7, &login);
    }
}

// FUNCTION: 0x00434530
void Fesl::ConnectionState10::HandleNuGetTosResponse(TxnPacket *response, int unused)
{
    if (response->GetStatus() == 0)
    {
        Fesl::TermsOfServiceReply reply;
        reply.packet = response;
        if (!response->GetString("version", reply.version, sizeof(reply.version)))
            reply.version[0] = 0;
        const int len = strlen(reply.packet->GetData());
        ConnectionSession *replySession = GetConnectionStateMachine()->session;
        char *text = replySession->AllocTermsOfService(len);
        if (text)
            reply.packet->GetString("tos", text, len);
        const char *version = reply.version;
        CopyText(GetConnectionStateMachine()->tosVersion, version, sizeof(reply.version));
        ConnectionStateMachine *owner = GetConnectionStateMachine();
        const ConnectionSession *session = owner->session;
        char *terms = session->termsOfService ? session->termsOfService : "";
        owner->GetListeners()->Notify1(&Fesl::ConnectionListener::OnTermsOfServiceReceived, terms);
    }
    else
        switch (record.mode)
        {
        case 0: {
            ConnectionStateMachine *owner = GetConnectionStateMachine();
            unsigned code = response->GetStatus();
            if (code == 0xa0 || code == 0xa3)
                SubmitTelemetryIntEvent(0x41434354, 0x45525252, code);
            NotifyAuthFailed(owner, code);
        }
        break;
        case 1: {
            ConnectionStateMachine *owner = GetConnectionStateMachine();
            unsigned code = response->GetStatus();
            if (code == 0xa0 || code == 0xa3)
                SubmitTelemetryIntEvent(0x41434354, 0x45525252, code);
            owner->GetListeners()->Notify1(&Fesl::ConnectionListener::OnTermsOfServiceError, code);
        }
        break;
        }
}

// FUNCTION: 0x004346A0
int Fesl::ConnectionState11::FUN_004346A0(TxnPacket *response)
{
    bool dispatch;
    int error;
    int result;
    ErrorContainerReader fields(response);
    int count = 0;
    error = 0;
    dispatch = true;
    result = 0x15;
    char names[128];
    char *allocated[32];
    FieldError pairs[32];
    clearText = false;
    while (fields.ReadNext(names, &error, 128))
    {
        if (!_stricmp(names, "parentalEmail"))
            clearText = true;
        else if (!_stricmp(names, "dob"))
        {
            if (error == 15)
            {
                clearText = true;
                dispatch = false;
                break;
            }
            if (error == 16)
            {
                result = -165;
                dispatch = false;
                break;
            }
        }
        int len = strlen(names) + 1;
        char *p = AllocateStorage<char>(len, 2);
        allocated[count] = p;
        char *src = names;
        char *dst = p;
        char ch;
        do
        {
            ch = *src++;
            *dst++ = ch;
        } while (ch);
        pairs[count].name = p;
        pairs[count].error = error;
        if (++count >= 32)
            break;
    }
    if (clearText)
    {
        ConnectionStateMachine *owner = GetConnectionStateMachine();
        AccountInfo *account = owner->session->account;
        owner->GetListeners()->Notify1(&Fesl::ConnectionListener::vf4C, account);
    }
    if (dispatch)
    {
        if (result == 0xa0 || result == 0xa3)
            SubmitTelemetryIntEvent(0x41434354, 0x45525252, result);
        NotifyLoginFailed(GetConnectionStateMachine(), result, count, pairs);
    }
    for (int i = 0; i < count; i++)
        Fesl::Allocator::GetInstance()->vf08_Free(allocated[i], 2);
    return result;
}

// FUNCTION: 0x00434880
void Fesl::ConnectionState12::HandleNuAddPersonaResponse(Fesl::TxnPacket *result, int unused)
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
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    if (code == 0xa0 || code == 0xa3)
        SubmitTelemetryIntEvent(0x41434354, 0x45525252, code);
    owner->GetListeners()->Notify1(&ConnectionListener::OnPersonaListFailed, code);
}

// FUNCTION: 0x00434950
void Fesl::ConnectionState12::HandleNuLoginPersonaResponse(TxnPacket *response, int unused)
{
    nameTransaction = 0;
    unsigned error = response->GetStatus();
    if (!error)
    {
        PersonaLoginReply reply(response);
        char *src = name;
        char *dst = GetConnectionStateMachine()->session->personaName;
        if (!src)
            *dst = 0;
        else
            strncpy(dst, src, 64);
        GetConnectionStateMachine()->SetAccountSession(reply.lkey, src, reply.userId);
        dispatcher->EnterState(14, 0);
    }
    else if (!FUN_00433F20(response->GetStatus()))
    {
        ConnectionStateMachine *owner = GetConnectionStateMachine();
        if (error == 0xa0 || error == 0xa3)
            SubmitTelemetryIntEvent(0x41434354, 0x45525252, error);
        owner->GetListeners()->Notify1(&Fesl::ConnectionListener::OnLoginError, error);
    }
}

// FUNCTION: 0x00434A70
void Fesl::ConnectionState12::HandleNuDisablePersonaResponse(Fesl::TxnPacket *s, int)
{
    valueTransaction = 0;
    unsigned int code = s->GetStatus();
    if (code == 0)
    {
        dispatcher->EnterState(0xc, 0);
        return;
    }
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    if (code == 0xa0 || code == 0xa3)
        SubmitTelemetryIntEvent(0x41434354, 0x45525252, code);
    owner->GetListeners()->Notify1(&ConnectionListener::vf34, code);
}

namespace Fesl
{
// Handler 14's state listener: a failed theater connection reports the error; once the connection the hub uses is
// up (status 3), the dispatcher takes over listening to it.
// FUNCTION: 0x00434AF0
void Fesl::ConnectionState14::OnStateChange(int value, TransactorImpl *connection, int *error)
{
    ServiceHubImpl *hub = g_feslServiceHub;
    if (!value)
    {
        int code = -201;
        if (error)
            code = *error;
        GetConnectionStateMachine()->ReportError(code, 2, 5, "");
    }
    else if (value == 3 && hub->theaterTransactor == connection)
    {
        pending = true;
        hub->theaterTransactor->stateNotifier->RemoveListener(this);
        ConnectionStateListener *owner = GetConnectionStateMachine();
        TransactorImpl *transactor = hub->theaterTransactor;
        transactor->stateNotifier->AddListener(owner, transactor);
    }
}

} // namespace Fesl

static inline void DispatchConnectionEvent(void *entry,
                                           void (Fesl::ConnectionListener::*callback)(Fesl::SessionNames *),
                                           Fesl::SessionNames *notice)
{
    if (Fesl::ConnectionListener *listener = static_cast<Fesl::ConnectionListener *>(entry))
        (listener->*callback)(notice);
}

static inline void NotifyLoginSuccess(Fesl::ListenerList *list, Fesl::SessionNames *notice)
{
    void (Fesl::ConnectionListener::*callback)(Fesl::SessionNames *) = &Fesl::ConnectionListener::OnLoginSuccess;
    void **entry = list->entries.begin();
    void **end = list->entries.end();
    ++list->dispatchDepth;
    for (; entry != end; ++entry)
        DispatchConnectionEvent(*entry, callback, notice);
    DispatchConnectionEvent(list->extraEntry, callback, notice);
    --list->dispatchDepth;
}

Fesl::CriticalSection *GetGlobalCriticalSection();

// FUNCTION: 0x00434B90
void Fesl::ConnectionState15::vf0C()
{
    bool ok = true;
    ListenerList *c = g_feslConnectionManager->GetStateListeners();
    for (unsigned i = 0; ok && i < c->GetCount(); ++i)
    {
        ConnectionLifecycleListener *item = GetStateListener(c, i);
        int state = item->vf24();
        if (state == 5)
        {
            ConnectionStateMachine *m = GetConnectionStateMachine();
            int x = item->vf2C();
            m->ReportError(x, 2, 5, "");
            return;
        }
        ok = state == 3 || state == 4;
        if (!ok)
            item->vf20(GetGlobalCriticalSection()->GetTickCount());
    }
    if (!ok)
        return;
    GetConnectionStateMachine()->connectionState = 5;
    dispatcher->EnterState(17, 0);
    char *src = GetConnectionStateMachine()->session->encryptedLoginInfo;
    if (*src)
    {
        SessionNames e;
        char *name = GetConnectionStateMachine()->session->personaName;
        strncpy(e.text, src, sizeof(e.text));
        if (name)
            strncpy(e.shortText, name, sizeof(e.shortText));
        else
            e.shortText[0] = 0;
        ConnectionStateMachine *m = GetConnectionStateMachine();
        NotifyLoginSuccess(m->GetListeners(), &e);
    }
    else
    {
        NotifyLoginSuccess(GetConnectionStateMachine()->GetListeners(), 0);
    }
}

extern const char *g_localeCodes[];

namespace Fesl
{
// FUNCTION: 0x00434D60 Fesl::DefaultConnectionManager::`scalar deleting destructor'

}

// FUNCTION: 0x00434D90
void Fesl::ConnectionState3::OnActivate(const void *unused)
{
    GetConnectionStateMachine()->connectionState = 1;
    bool success = DirtySDK::NetConnConnect(0, 0, 0) >= 0;
    connected = success;
    if (!success)
    {
        connected = success;
        GetConnectionStateMachine()->ReportError(0xffffff37, 2, 5, "");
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
            GetConnectionStateMachine()->ReportError(-201, 2, 5, "");
            connected = false;
        }
    }
}

} // namespace Fesl

// FUNCTION: 0x00434ED0 eastl::vector<Fesl::CountryTableInterface::Entry *,eastl::allocator>::DoInsertValue
// FUNCTION: 0x00434E40 eastl::vector<Fesl::CountryTableInterface::Entry *,eastl::allocator>::reserve

namespace Fesl
{
// FUNCTION: 0x00434FD0
void DefaultConnectionManager::FUN_00434FD0()
{
    if (g_feslConnectionManager)
    {
        ConnectionStateMachine *dispatcher =
            static_cast<DefaultConnectionManager *>(g_feslConnectionManager)->dispatcher;
        if (dispatcher)
            dispatcher->EndSession();
        g_feslConnectionManager->vf37();
        delete g_feslConnectionManager;
        g_feslConnectionManager = 0;
        delete dispatcher;
        NullLogger::GetInstance()->vf20();
    }
}

} // namespace Fesl

// FUNCTION: 0x00435070
Fesl::ConnectionSession::ConnectionSession() : settings(g_localeCodes[0])
{
    countries = new CountryTable;
    names = new TextList;
    personas = new TextList;
    account = new AccountInfo;
    encryptedLoginInfo[0] = 0;
    personaName[0] = 0;
    termsOfService = 0;
}

inline Fesl::ConnectionSession::~ConnectionSession()
{
    Reset();
    delete account;
    delete countries;
    delete names;
    delete personas;
}

// FUNCTION: 0x00435150 Fesl::TextList::`scalar deleting destructor'

// FUNCTION: 0x00435190
Fesl::ConnectionStateMachine::ConnectionStateMachine(::ServiceHubImpl *hubArg, unsigned flags)
    : overrideListeners(0), connectionState(0), networkState(0), hub(hubArg), pendingOps(0), closing(0),
      transportConnected(0), authBypassed(0), flags12C(flags), connectionMode(0), keepNetworkUp(0)
{
    personaLkeyFirst = 0;
    session = new ConnectionSession;
    sessionText[0] = 0;
    tosVersion[0] = 0;
}

// FUNCTION: 0x00435250
Fesl::ConnectionStateMachine::~ConnectionStateMachine()
{
    const HandlerMap &handlers = table;
    for (HandlerMap::const_iterator it = handlers.begin(); it != handlers.end(); ++it)
    {
        if (it->second)
            delete it->second;
    }
    delete session;
}

#pragma pointers_to_members(full_generality, multiple_inheritance)

namespace Fesl
{
// Request builders use the hub's service table directly. Dispatch uses the virtual getter in some states.
static inline AccountService *GetAccountService(ConnectionStateMachine *machine)
{
    return static_cast<AccountService *>(machine->hub->services[0]);
}

// FUNCTION: 0x00435360
void Fesl::ConnectionState7::NuLogin(const char *nuid, const char *password, const char *info, char encrypted,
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
        }
        if (info && hasText)
            GetAccountService(GetConnectionStateMachine())->NuLogin(&request, 0, 0, encrypted, info, tos);
        else
            GetAccountService(GetConnectionStateMachine())->NuLogin(&request, nuid, password, encrypted, 0, tos);
        void (ConnectionState7::*method)(TxnPacket *, int) = &ConnectionState7::HandleNuLoginResponse;
        AccountService *account = GetConnectionStateMachine()->hub->GetService0();
        account->vf00()->SendRequest(&request, this, method, 0, 20000);
        pendingRequestId = request.GetTransactionId();
        data = LoginCredentials(nuid, password, info, encrypted);
    }
}

} // namespace Fesl

#pragma pointers_to_members(full_generality, multiple_inheritance)

// Builds and schedules a request, or reports a missing argument.
// FUNCTION: 0x00435480
void Fesl::ConnectionState8::vf3C(const char *value)
{
    if (value)
    {
        TxnPacket request;
        if (data.encryptedInfo[0])
            GetAccountService(GetConnectionStateMachine())->NuEntitleGame(&request, 0, 0, data.encryptedInfo, value, 0);
        else
            GetAccountService(GetConnectionStateMachine())
                ->NuEntitleGame(&request, data.nuid, data.password, 0, value, 0);
        void (ConnectionState8::*method)(TxnPacket *, int) = &ConnectionState8::HandleNuEntitleGameResponse;
        AccountService *account = GetConnectionStateMachine()->hub->GetService0();
        account->vf00()->SendRequest(&request, this, method, 0, 10000);
    }
    else
    {
        NotifyAuthFailed(GetConnectionStateMachine(), 0x15);
    }
}

namespace Fesl
{
// Requests the text for a country code.
// FUNCTION: 0x00435560
void ConnectionState10::NuGetTos(const char *code)
{
    TxnPacket request;
    if (code && !*code)
        code = 0;
    GetAccountService(GetConnectionStateMachine())->NuGetTos(&request, code);
    void (ConnectionState10::*method)(TxnPacket *, int) = &ConnectionState10::HandleNuGetTosResponse;
    TransactorImpl *transactor = GetAccountService(GetConnectionStateMachine())->vf00();
    transactor->SendWithCallback(&request, MemberCallback(this, method), 0, 30000);
}

// FUNCTION: 0x00435610
void Fesl::ConnectionState10::vf4C()
{
    NuGetTos(record.countryCode);
}

} // namespace Fesl

// FUNCTION: 0x00435620
void Fesl::ConnectionState11::HandleNuAddAccountResponse(TxnPacket *response, int unused)
{
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    pendingRequestId = 0;
    AccountInfo *account = owner->session->account;
    unsigned int result = response->GetStatus();
    if (result == 0)
    {
        LoginCredentials login(account->name, account->password, returnEncryptedInfo);
        dispatcher->EnterState(7, &login);
        return;
    }
    if (result == 0x15)
    {
        result = FUN_004346A0(response);
        if (result == 0x15)
            return;
    }
    owner = GetConnectionStateMachine();
    if (result == 0xa0 || result == 0xa3)
        SubmitTelemetryIntEvent(0x41434354, 0x45525252, result);
    NotifyLoginFailed(owner, result);
}

namespace Fesl
{
// Copies a record and submits a request with a callback.
// FUNCTION: 0x00435730
void ConnectionState12::NuAddPersona(const NameRequest *source)
{
    char buffer[128];
    TxnPacket request(buffer, 128);
    NameRequest *allocated = AllocateStorage<NameRequest>();
    record = allocated;
    if (allocated)
        new (allocated) NameRequest;
    record->CopyFrom(source);
    GetAccountService(GetConnectionStateMachine())->NuAddPersona(&request, source->name);
    void (ConnectionState12::*method)(TxnPacket *, int) = &ConnectionState12::HandleNuAddPersonaResponse;
    AccountService *account = GetConnectionStateMachine()->hub->GetService0();
    TransactorImpl *transactor = account->vf00();
    transactor->SendWithCallback(&request, MemberCallback(this, method), 0, 10000);
    recordTransaction = request.GetTransactionId();
}

// FUNCTION: 0x00435840
void Fesl::ConnectionState12::NuLoginPersona(const char *text)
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
        GetAccountService(GetConnectionStateMachine())->NuLoginPersona(&request, text);
        void (ConnectionState12::*method)(TxnPacket *, int) = &ConnectionState12::HandleNuLoginPersonaResponse;
        AccountService *account = GetConnectionStateMachine()->hub->GetService0();
        account->vf00()->SendRequest(&request, this, method, 0, 10000);
        nameTransaction = request.GetTransactionId();
    }
}

// Initializes request fields, dispatches the request, and saves its handle.
// FUNCTION: 0x004358F0
void ConnectionState12::vf48(char *value)
{
    if (valueTransaction == 0)
    {
        char buffer[0x100];
        TxnPacket request(buffer, 0x100);
        GetAccountService(GetConnectionStateMachine())->NuDisablePersona(&request, value);
        void (ConnectionState12::*method)(TxnPacket *, int) = &ConnectionState12::HandleNuDisablePersonaResponse;
        AccountService *account = GetConnectionStateMachine()->hub->GetService0();
        account->vf00()->SendRequest(&request, this, method, 0, 10000);
        valueTransaction = request.GetTransactionId();
    }
}

} // namespace Fesl

namespace
{
} // namespace

// FUNCTION: 0x00435990
void Fesl::CountryStore::Reserve(int count)
{
    Clear();
    if (!entries)
    {
        Entries *p = AllocateStorage<Entries>();
        entries = p;
        if (p)
            new (p) Entries;
    }
    if (count > 0)
        entries->reserve(count);
}

// FUNCTION: 0x004359F0
void Fesl::CountryStore::Append(const CountryRecord *source)
{
    if (!entries)
        Reserve(0);
    Fesl::CountryTableInterface::Entry *p = AllocateStorage<Fesl::CountryTableInterface::Entry>();
    if (p)
        memset(p, 0, sizeof(*p));
    memcpy(p, source, sizeof(*p));
    entries->push_back(p);
}

namespace Fesl
{
static inline FrameworkParametersImpl *GetFrameworkSettings(TitleParametersImpl *parameters)
{
    return static_cast<FrameworkParametersImpl *>(parameters->GetFrameworkParameters());
}

// FUNCTION: 0x00435AA0
int DefaultConnectionManager::FUN_00435AA0(::ServiceHubImpl *hub, unsigned flags)
{
    int result = 0;
    if (!g_feslConnectionManager)
    {
        g_feslConnectionManager = new DefaultConnectionManager(new ConnectionStateMachine(hub, flags));
        if (g_feslConnectionManager)
        {
            g_feslConnectionManager->RegisterStates();
            static_cast<DefaultConnectionManager *>(g_feslConnectionManager)->listeners.extraEntry =
                NullLogger::GetInstance()->vf30();
            result = static_cast<DefaultConnectionManager *>(g_feslConnectionManager)->dispatcher->StartSession();
            if (!result)
            {
                if (g_feslConnectionManager->vf36() < 0)
                    result = -0x73;
                else
                {
                    TitleParametersImpl *parameters = g_feslTitleParameters;
                    if (GetFrameworkSettings(parameters)->lookup.address != 0)
                    {
                        FrameworkParametersImpl *fp = GetFrameworkSettings(parameters);
                        DirtySDK::SocketControl(0, 'ladr', fp->lookup.address, 0, 0);
                    }
                    g_feslTitleParameters->Dump("Logging TitleParameters.");
                    TelemetryManagerImpl *telemetry =
                        static_cast<TelemetryManagerImpl *>(g_feslServiceHub->managers[7]);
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
        const int position = index;
        if (entries && position < static_cast<int>(entries->size()) && position >= 0)
        {
            Entries &v = *entries;
            Entries::iterator it = v.begin() + index;
            Entry *value = *it;
            v.erase(it);
            Fesl::Allocator::GetInstance()->vf08_Free(value, 0);
        }
        if (entries)
        {
            Entry *p = AllocateStorage<Entry>();
            if (p)
                memset(p, 0, sizeof(*p));
            *p = record;
            entries->insert(entries->begin() + destination, p);
        }
    }
}

namespace Fesl
{
// FUNCTION: 0x00435DE0
void ConnectionState7::OnActivate(const void *value)
{
    ConnectionStateMachine *machine = GetConnectionStateMachine();
    pendingRequestId = 0;
    SessionSettings *settings = &machine->session->settings;
    if (!machine->authBypassed)
    {
        if (settings->names.text[0])
        {
            NuLogin(0, 0, settings->names.text, 1, machine->tosVersion[0] ? machine->tosVersion : 0);
            return;
        }
        if (settings->mode == 0 || settings->mode == 1)
        {
            FUN_00433F20(-220);
            return;
        }
    }
    if (!value)
    {
        machine->GetListeners()->Notify(&ConnectionListener::OnConnected);
        return;
    }
    const LoginCredentials *login = GetActivation<LoginCredentials, 2>(value);
    NuLogin(login->nuid, login->password, login->encryptedInfo, login->returnEncryptedInfo,
            machine->tosVersion[0] ? machine->tosVersion : 0);
}

// FUNCTION: 0x00435EA0
void ConnectionState7::vf38(const char *nuid, const char *password, const char *info, char encrypted)
{
    NuLogin(nuid, password, info, encrypted, 0);
}

} // namespace Fesl

// FUNCTION: 0x00435EC0
void Fesl::ConnectionState9::HandleGetCountryListResponse(TxnPacket *field, int unused)
{
    if (!field->GetStatus())
    {
        CountryListReader list;
        CountryRecord item;
        list.Init(field);
        int count = 0;
        while (list.ReadNext(&item))
            ++count;
        CountryTable *record = GetConnectionStateMachine()->session->countries;
        record->Reserve(count);
        list.Reset();
        while (list.ReadNext(&item))
            record->Append(&item);
        GetConnectionStateMachine()->GetListeners()->Notify1(&ConnectionListener::OnCountryListReceived, record);
    }
    else
    {
        ConnectionStateMachine *t = GetConnectionStateMachine();
        const int error = field->GetStatus();
        if (error == 0xa0 || error == 0xa3)
            SubmitTelemetryIntEvent(0x41434354, 0x45525252, error);
        t->GetListeners()->Notify1(&ConnectionListener::OnTermsOfServiceError, error);
    }
}

// Filters an optional object pointer, copies it into the embedded CountryActivation,
// then updates the trailing data.
// FUNCTION: 0x00435FE0
void Fesl::ConnectionState10::OnActivate(const void *param)
{
    const CountryActivation *value = GetActivation<CountryActivation, 4>(param);
    record = *value;
    NuGetTos(record.countryCode);
}

namespace Fesl
{
// Starts a Fesl request for the supplied input.
// FUNCTION: 0x00436020
void ConnectionState11::NuAddAccount(const AccountInfo *account, char flag)
{
    if (!pendingRequestId)
    {
        TxnPacket request;
        returnEncryptedInfo = flag;
        if (account != GetConnectionStateMachine()->session->account)
            *GetConnectionStateMachine()->session->account = *account;
        FeslDate dob(account->birthDate);
        AccountService *service = GetAccountService(GetConnectionStateMachine());
        service->NuAddAccount(&request, account->name, account->password, account->globalOptin,
                              account->thirdPartyOptin, account->parentalEmail, &dob, 0, 0, 1, 0, 0, 0, 0,
                              account->zipCode, account->country, account->language,
                              GetConnectionStateMachine()->tosVersion[0] ? GetConnectionStateMachine()->tosVersion : 0);
        void (ConnectionState11::*method)(TxnPacket *, int) = &ConnectionState11::HandleNuAddAccountResponse;
        AccountService *accountService = GetAccountService(GetConnectionStateMachine());
        accountService->vf00()->SendRequest(&request, this, method, 0, 20000);
        pendingRequestId = request.GetTransactionId();
    }
}

} // namespace Fesl

// FUNCTION: 0x00436140
void Fesl::ConnectionState12::vf44(const NameRequest *source)
{
    if (recordTransaction == 0)
    {
        return NuAddPersona(source);
    }
}

// FUNCTION: 0x00436150
void Fesl::ConnectionState12::vf40(const char *text)
{
    NuLoginPersona(text);
}

// FUNCTION: 0x00436160
void Fesl::TextStore::Reserve(int count)
{
    Clear();
    if (!strings)
    {
        strings = AllocateStorage<Strings>();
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
        Reserve(0);
    eastl::string *entry = AllocateStorage<eastl::string>();
    if (entry)
        entry = new (entry) eastl::string();
    if (source != entry)
        entry->assign(source->begin(), source->end());
    strings->push_back(entry);
}

// FUNCTION: 0x00436290
void Fesl::ConnectionManagerImpl::AddConnectionListener(ConnectionListener *listener)
{
    if (listener != 0)
        listeners.Add(listener);
}

// FUNCTION: 0x004362B0
void Fesl::ConnectionManagerImpl::AddStateListener(ConnectionLifecycleListener *listener)
{
    if (listener != 0)
        stateListeners.Add(listener);
}

namespace Fesl
{
// Initializes a request and submits it to the service with a callback.
// FUNCTION: 0x004362D0
void ConnectionState9::GetCountryList()
{
    TxnPacket request;
    GetAccountService(GetConnectionStateMachine())->GetCountryList(&request);
    void (ConnectionState9::*method)(TxnPacket *, int) = &ConnectionState9::HandleGetCountryListResponse;
    AccountService *account = GetConnectionStateMachine()->hub->GetService0();
    TransactorImpl *transactor = account->vf00();
    transactor->SendWithCallback(&request, MemberCallback(this, method), 0, 10000);
}

// FUNCTION: 0x00436370
void Fesl::ConnectionState9::vf4C()
{
    GetCountryList();
}

} // namespace Fesl

// FUNCTION: 0x00436380
void Fesl::ConnectionState11::OnActivate(const void *value)
{
    pendingRequestId = 0;
    clearText = 0;
    const Activation *p = GetActivation<Activation, 5>(value);
    ConnectionStateMachine *owner = GetConnectionStateMachine();
    AccountInfo *account = owner->session->account;
    if (p)
    {
        createFlags = p->createFlags;
        if (p->send)
        {
            NuAddAccount(account, p->unknown9);
            return;
        }
    }
    else
    {
        createFlags = 0;
    }
    owner->GetListeners()->Notify1(&Fesl::ConnectionListener::OnAccountCreated, account);
}

namespace Fesl
{
// FUNCTION: 0x00436400
void Fesl::ConnectionState11::vf34(const AccountInfo *account, int flag)
{
    NuAddAccount(account, flag);
}

} // namespace Fesl

// FUNCTION: 0x00436410
void Fesl::ConnectionState12::HandleNuGetPersonasResponse(Fesl::TxnPacket *input, int unused)
{
    PersonaListReader tags;
    tags.Init(input);
    TextList *list = GetConnectionStateMachine()->session->personas;
    unsigned error = input->GetStatus();
    if (error)
    {
        Fesl::Debug::GetInstance()->Printf(0x80, "ConnMgr: Error enumerating Personas (%d)\n", error);
        list->Clear();
    }
    else
    {
        int count = 0;
        char buffer[256];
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
    GetConnectionStateMachine()->GetListeners()->Notify1(&ConnectionListener::OnPersonaListReceived, list);
}

// Processes a response and dispatches the resulting list or error.
// FUNCTION: 0x004365F0
void ConnectionState13::HandleNuSuggestPersonasResponse(TxnPacket *input, int unused)
{
    pendingRequestId = 0;
    if (!input->GetStatus())
    {
        NameListReader context;
        context.Init(input);
        TextList *owner = GetConnectionStateMachine()->session->names;
        owner->Reserve(4);
        char buffer[256];
        while (context.ReadNext(buffer, 256))
        {
            eastl::string value(buffer);
            owner->Append(&value);
        }
        GetConnectionStateMachine()->GetListeners()->Notify2(&ConnectionListener::OnPersonaNameSuggested, owner,
                                                             record);
    }
    else
    {
        ConnectionStateMachine *machine = GetConnectionStateMachine();
        int result = input->GetStatus();
        if (result == 0xa0 || result == 0xa3)
            SubmitTelemetryIntEvent(0x41434354, 0x45525252, result);
        NotifyLoginFailed(machine, result);
    }
}

namespace Fesl
{
// FUNCTION: 0x00436800
void ConnectionState9::OnActivate(const void *value)
{
    ConnectionSession *session = GetConnectionStateMachine()->session;
    *session->account = AccountInfo();
    GetCountryList();
}

// Starts the login the activation asks for.
// FUNCTION: 0x00436840
void ConnectionState12::OnActivate(const void *value)
{
    const Activation *p = GetActivation<Activation, 6>(value);
    int kind = p ? p->kind : 0;
    name[0] = 0;
    switch (kind)
    {
    case 0: {
        char buffer[128];
        TxnPacket fields(buffer, 128);
        GetAccountService(GetConnectionStateMachine())->vf64(&fields);
        void (ConnectionState12::*method)(TxnPacket *, int) = &ConnectionState12::HandleNuGetPersonasResponse;
        AccountService *account = GetConnectionStateMachine()->hub->GetService0();
        account->vf00()->SendRequest(&fields, this, method, 0, 10000);
        break;
    }
    case 1:
        NuAddPersona(&p->record);
        break;
    case 2:
        NuLoginPersona(p->name);
        break;
    }
}

// FUNCTION: 0x00436920
void ConnectionState13::OnActivate(const void *value)
{
    const NameRequest *source = &GetActivation<NameActivation, 7>(value)->record;
    record = AllocateStorage<NameRequest>();
    if (record)
        new (record) NameRequest;
    record->CopyFrom(source);
    char buffer[0x400];
    TxnPacket request(buffer, sizeof(buffer));
    GetAccountService(GetConnectionStateMachine())
        ->NuSuggestPersonas(&request, source->name, source->strings, source->stringCount, 4);
    void (ConnectionState13::*method)(TxnPacket *, int) = &ConnectionState13::HandleNuSuggestPersonasResponse;
    AccountService *account = GetConnectionStateMachine()->hub->GetService0();
    TransactorImpl *transactor = account->vf00();
    transactor->SendWithCallback(&request, MemberCallback(this, method), 0, 10000);
    pendingRequestId = request.GetTransactionId();
}
} // namespace Fesl
