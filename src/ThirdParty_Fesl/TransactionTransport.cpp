// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/TransactionTransport.h"
#include "DirtySDK/TagField.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/TheaterTransactionTransport.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"

extern const char *DAT_00BF148C;
extern const char *DAT_00BF1490;
extern const char *DAT_00BF1494;

// FUNCTION: 0x0041E290 Fesl::TransactionTransport::`scalar deleting destructor'
Fesl::TransactionTransport::~TransactionTransport()
{
}

bool Fesl::TransactionTransport::vf10(TxnPacket *, char *, int)
{
    return false;
}

bool Fesl::TransactionTransport::vf20(const TxnPacket *)
{
    return false;
}

int Fesl::TransactionTransport::vf24(TxnPacket *)
{
    return 0;
}

bool Fesl::TransactionTransport::vf28(const TxnPacket *)
{
    return false;
}

// folded in the exe with Stub::ReturnFalse_4 (0x0091FC50)
bool Fesl::FeslTransactionTransport::vf1C(const TxnPacket *)
{
    return false;
}

// folded in the exe with Stub::ReturnFalse_4 (0x0091FC50)
bool Fesl::TheaterTransactionTransport::vf1C(const TxnPacket *)
{
    return false;
}

// Slot 5 of both transaction transports (vftables 0x00AE2770 and 0x00AE279C): the hub's service 18 handles the packet.
// FUNCTION: 0x00420A70
Fesl::TxnService *Fesl::TheaterTransactionTransport::vf14(::ServiceHubImpl *hub, Fesl::TxnPacket *)
{
    return static_cast<Fesl::TxnService *>(hub->services[18]);
}

// FUNCTION: 0x00425450
bool Fesl::FeslTransactionTransport::vf20(const Fesl::TxnPacket *packet)
{
    return (packet->GetFlags() >> 29 & 1) != 0;
}

// FUNCTION: 0x00425460
int Fesl::FeslTransactionTransport::vf24(Fesl::TxnPacket *packet)
{
    const char *value = packet->Find(DAT_00BF148C);
    if (value != 0)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// FUNCTION: 0x004254C0
void Fesl::TheaterTransactionTransport::vf04(Fesl::TxnPacket *packet, int value)
{
    packet->SetNumber(DAT_00BF1490, value);
}

// FUNCTION: 0x004254E0
void __stdcall FUN_004254E0(Fesl::TxnPacket *packet, int value)
{
    packet->SetNumber(DAT_00BF1494, value);
}

const char *DAT_00BF148C = "decodedSize";
const char *DAT_00BF1490 = "TID";
const char *DAT_00BF1494 = "TID";
Fesl::FeslTransactionTransport DAT_00BF1DDC;
Fesl::TheaterTransactionTransport DAT_00BF1DE0;
