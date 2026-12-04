// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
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
#include "Fesl/CountryTableInterface.h"
#include "Fesl/LoginCredentials.h"
#include "Fesl/ConnectionState8.h"
#include "Fesl/LoginReply.h"
#include "Fesl/SessionNames.h"
#include "Fesl/NameRequest.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/CountryTable.h"
#include "Fesl/ConnectionState13.h"
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/ConnectionState9.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/TextList.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/TitleParametersImpl.h"
#include "DirtySDK/NetConn.h"
#include <new>

Fesl::ConnectionManagerImpl *DAT_00C1DA20 = 0;
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/SystemService.h"
#include "Fesl/ConnectionState6.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/CountryActivation.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/CoreServicesRegistration.h"
#include "Fesl/ChunkService.h"
#include "Fesl/AccountService.h"
#include "Fesl/ConnectionState1.h"
#include "Fesl/ConnectionState2.h"
#include "Fesl/ConnectionState7.h"
#include "Fesl/ConnectionState14.h"
#include "Fesl/ConnectionState18.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "Fesl/ConnectionState16.h"
#include "Fesl/ConnectionState11.h"
#include "Fesl/ConnectionState15.h"
#include "Fesl/NameActivation.h"
#include "Fesl/AccountInfo.h"
#include <time.h>
__int64 FUN_00420D40();
using namespace Fesl;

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
        stateListeners.Notify1(&ConnectionLifecycleListener::vf08, value);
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

// Searches the listener list and clears the matching entry.
// From src/ThirdParty_Fesl/0x004332E0_FUN_004332E0.cpp
// FUNCTION: 0x004332E0
void ConnectionManagerImpl::RemoveConnectionListener(ConnectionListener *listener)
{
    if (listener)
    {
        void **p = listeners.entries.first;
        if (p != listeners.entries.last)
        {
            do
            {
                if (*p == listener)
                {
                    *p = 0;
                    return;
                }
                ++p;
            } while (p != listeners.entries.last);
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
        void **p = stateListeners.entries.first;
        if (p != stateListeners.entries.last)
        {
            for (;;)
            {
                if (*p == value)
                    break;
                ++p;
                if (p != stateListeners.entries.last)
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

// FUNCTION: 0x00433DE0 Fesl::ConnectionManagerImpl::`scalar deleting destructor'
