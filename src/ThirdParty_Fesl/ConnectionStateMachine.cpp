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
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/FeslUnknown_00431160.h"
#include "Fesl/FeslUnknown_004311F0.h"
#include "Fesl/ConnectionState8.h"
#include "Fesl/FeslUnknown_00431280.h"
#include "Fesl/FeslUnknown_00431300.h"
#include "Fesl/FeslUnknown_00431710.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/ConnectionState13.h"
#include "Fesl/DefaultConnectionManager.h"
#include "Fesl/ConnectionState9.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/FeslUnknown_00433E60.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/TitleParametersImpl.h"
#include "DirtySDK/NetConn.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
using namespace Fesl;

// From src/ThirdParty_Fesl/0x00431AA0_FUN_00431AA0.cpp
// FUNCTION: 0x00431AA0
void ConnectionStateMachine::FUN_0042C430(unsigned key, int arg)
{
    StateMachine::FUN_0042C430(key, arg);
}

// From src/ThirdParty_Fesl/0x00431AB0_FUN_00431AB0.cpp
// FUNCTION: 0x00431AB0
void ConnectionStateMachine::FUN_00431AB0()
{
    int list[10] = {7, 8, 9, 10, 11, 12, 13, 14, 15, -1};
    for (int i = 0; list[i] != -1; i++)
    {
        if (activeHandler->key == list[i])
        {
            if (session->settings.mode == 1)
            {
                FUN_0042C430(0x10, 0);
                return;
            }
            FUN_0042C430(0x12, 0);
            return;
        }
    }
}
