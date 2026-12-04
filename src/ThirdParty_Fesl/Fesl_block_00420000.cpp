// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/TxnPacket.h"
#include "TransactorImpl.h"
#include "ServiceHubImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/CriticalSection.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/TheaterTransactionTransport.h"

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;

// From src/ThirdParty_Fesl/0x00420A70_FUN_00420A70.cpp
// Slot 5 of both transaction transports (vftables 0x00AE2770 and 0x00AE279C): the hub's service 18 handles the packet.
// FUNCTION: 0x00420A70
Fesl::TxnService *Fesl::TheaterTransactionTransport::vf14(::ServiceHubImpl *hub, Fesl::TxnPacket *)
{
    return static_cast<Fesl::TxnService *>(hub->services[18]);
}
