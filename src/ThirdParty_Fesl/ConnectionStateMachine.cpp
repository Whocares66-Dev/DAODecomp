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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/DebugImpl.h"
#include "Fesl/ConnectionStateHandler.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/CountryActivation.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/ConnectionState14.h"
#include "Fesl/ConnectionState16.h"
#include "Fesl/ConnectionState11.h"
#include "Fesl/ConnectionState15.h"
#include "Fesl/NameActivation.h"
using namespace Fesl;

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

// FUNCTION: 0x00433370
int Fesl::ConnectionStateMachine::StartSession()
{
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->InitializeInitTimeServices();
    ListenerList *list = DAT_00C1DA20->GetStateListeners();
    list->Notify(&ConnectionLifecycleListener::vf04);
    for (unsigned i = 0; i < list->GetCount(); ++i)
    {
        ConnectionLifecycleListener *listener = static_cast<ConnectionLifecycleListener *>(list->entries.first[i]);
        if (listener->vf24() == 5)
            return listener->vf2C();
    }
    EnterState(0, 0);
    return 0;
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
    DAT_00C1DA20->GetStateListeners()->Notify(&ConnectionLifecycleListener::vf1C);
    static_cast<ServiceRegistrar *>(DAT_00C1DA08->GetSubobject1D8())->ShutdownInitTimeServices();
}
