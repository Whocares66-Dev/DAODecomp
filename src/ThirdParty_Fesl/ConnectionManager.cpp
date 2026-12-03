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
#include "Fesl/FeslUnknown_00431E30.h"
#include "Fesl/FeslUnknown_00431280.h"
#include "Fesl/FeslUnknown_00431300.h"
#include "Fesl/FeslUnknown_00431710.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/FeslUnknown_00431E40.h"
#include "Fesl/FeslUnknown_00431F10.h"
#include "Fesl/FeslUnknown_004328C0.h"
#include "Fesl/FeslUnknown_004337B0.h"
#include "Fesl/FeslUnknown_00433E60.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/TitleParametersImpl.h"
#include "DirtySDK/NetConn.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace Fesl;

extern Fesl::AllocatorImpl *DAT_00C1D9E0;

extern Fesl::TitleParametersImpl *DAT_00C1DA08;

extern Fesl::FeslUnknown_0041E860 DAT_00BF1DD4;

extern Fesl::FeslTransactionTransport DAT_00BF1DDC;

Fesl::HostResolverImpl *FUN_00428400(ServiceHubImpl *hub); // 0x00428400

Fesl::AriesConnection *FUN_00426D60(int size); // 0x00426D60

namespace DirtySDK
{
// The exe pushes the shutdown flags (0x00431F40); NetConn.h declares the call without them.
int __cdecl NetConnShutdown(int flags);

} // namespace DirtySDK

__forceinline Fesl::StateHandler::~StateHandler()
{
}

// From src/ThirdParty_Fesl/0x004311A0_FUN_004311A0.cpp
// FUNCTION: 0x004311A0 Fesl::ConnectionManager::`scalar deleting destructor'
void EmitConnectionInterfaceDestructor(ConnectionManager *connection)
{
    connection->ConnectionManager::~ConnectionManager();
}

__forceinline FeslUnknown_00431E40::~FeslUnknown_00431E40()
{
    if (record)
    {
        record->FUN_00431710(0, 0);
        Allocator::GetInstance()->vf08_Free(record, 0);
    }
}

template <class Receiver>
void TransactorImpl::FUN_00433700(TxnPacket *request, Receiver *receiver, void (Receiver::*method)(TxnPacket *, int),
                                  int flags, int timeout)
{
    FUN_004305B0(request, MemberCallback(receiver, method), (void *)flags, timeout);
}

template void TransactorImpl::FUN_00433700<FeslUnknown_004337B0>(TxnPacket *, FeslUnknown_004337B0 *,
                                                                 void (FeslUnknown_004337B0::*)(TxnPacket *, int), int,
                                                                 int);

template void TransactorImpl::FUN_00433700<FeslUnknown_00431E30>(TxnPacket *, FeslUnknown_00431E30 *,
                                                                 void (FeslUnknown_00431E30::*)(TxnPacket *, int), int,
                                                                 int);
