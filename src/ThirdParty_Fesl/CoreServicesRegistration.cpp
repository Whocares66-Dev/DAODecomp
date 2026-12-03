// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/FeslUnknown_00431180.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/CoreServicesRegistration.h"
#include "Fesl/Allocator.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/ChunkService.h"
#include "Fesl/SystemService.h"
#include "Fesl/AccountService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/FeslUnknown_00431C80.h"
#include "Fesl/FeslUnknown_00431CB0.h"
#include "Fesl/FeslUnknown_00431D60.h"
#include "Fesl/FeslUnknown_00431E30.h"
#include "Fesl/FeslUnknown_00431E40.h"
#include "Fesl/FeslUnknown_00431E50.h"
#include "Fesl/FeslUnknown_00431EF0.h"
#include "Fesl/TitleParametersImpl.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace Fesl;

extern Fesl::Allocator *DAT_00C1D9E0;

extern Fesl::Debug *DAT_00C1D9E8;

extern Fesl::TitleParametersImpl *DAT_00C1DA08;

extern Fesl::ConnectionManagerImpl *DAT_00C1DA20;

extern Fesl::FeslUnknown_0041E860 DAT_00BF1DD4;

Fesl::SystemService *FUN_00427400(ServiceHubImpl *hub); // 0x00427400

Fesl::AccountService *FUN_0042B8B0(ServiceHubImpl *hub); // 0x0042B8B0

Fesl::UserManagerImpl *FUN_00443550(ServiceHubImpl *hub); // 0x00443550

void FUN_0042EBD0(); // 0x0042EBD0: idles the FESL services

void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *direction); // 0x0042F070: logs a packet

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

__forceinline Fesl::TxnPacket::TxnPacket()
{
    data = 0;
    length = 0;
    capacity = 0;
    unk24 = 0;
    status = 0;
    unk1C = 0;
    messageType = 0;
    unk28 = 4;
    unk2C = 0;
    last = 0;
    first = 0;
    chunkCount = 0;
    ownsChunks = false;
}

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    FUN_0041F960();
}

// From src/ThirdParty_Fesl/0x0041F700_FUN_0041F700.cpp
// Tears down the core services (chunk, account, user manager).
// FUNCTION: 0x0041F700
void Fesl::CoreServicesRegistration::Shutdown()
{
    DAT_00C1D9E4->FUN_0041E330();
    UserManagerImpl *&manager = reinterpret_cast<UserManagerImpl *&>(DAT_00C1D9E4->managers[5]);
    if (manager)
        delete manager;
    manager = 0;
    FeslUnknown_00431180 *&account = reinterpret_cast<FeslUnknown_00431180 *&>(DAT_00C1D9E4->services[0]);
    if (account)
        delete account;
    account = 0;
    FeslUnknown_00431180 *&chunk = reinterpret_cast<FeslUnknown_00431180 *&>(DAT_00C1D9E4->services[4]);
    if (chunk)
        delete chunk;
    chunk = 0;
    FeslUnknown_00431180 *&system = reinterpret_cast<FeslUnknown_00431180 *&>(DAT_00C1D9E4->services[6]);
    if (system)
        delete system;
    system = 0;
}

namespace Fesl
{
// FUNCTION: 0x0041F7A0
const char *CoreServicesRegistration::Name()
{
    return "Core Services (Chunk, Account, UserManager)";
}

} // namespace Fesl

// From src/ThirdParty_Fesl/0x00430320_FUN_00430320.cpp
// Creates the hub's account, system and transport services and the
// achievement manager, then the FESL connection.
// FUNCTION: 0x00430320
void CoreServicesRegistration::Initialize()
{
    ServiceHubImpl *first = DAT_00C1D9E4;
    first->services[6] = FUN_00427400(DAT_00C1D9E4);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *mem = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(12, 0) : malloc(12);
    DAT_00C1D9E4->services[4] = mem ? new (mem) ChunkService(hub) : 0;
    ServiceHubImpl *second = DAT_00C1D9E4;
    second->services[0] = FUN_0042B8B0(DAT_00C1D9E4);
    ServiceHubImpl *third = DAT_00C1D9E4;
    third->managers[5] = FUN_00443550(DAT_00C1D9E4);
    DAT_00C1D9E4->FUN_00430000();
}
