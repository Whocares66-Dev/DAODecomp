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

// FUNCTION: 0x004252C0
Fesl::TxnService *Fesl::FeslTransactionTransport::vf14(::ServiceHubImpl *hub, Fesl::TxnPacket *fields)
{
    switch (fields->GetMessageType())
    {
    case 0x61636869:
        return static_cast<Fesl::TxnService *>(hub->services[1]);
    case 0x61636374:
        return static_cast<Fesl::TxnService *>(hub->services[0]);
    case 0x6173736f:
        return static_cast<Fesl::TxnService *>(hub->services[2]);
    case 0x626c6f62:
        return static_cast<Fesl::TxnService *>(hub->services[3]);
    case 0x63686e6b:
        return static_cast<Fesl::TxnService *>(hub->services[4]);
    case 0x636c7562:
        return static_cast<Fesl::TxnService *>(hub->services[5]);
    case 0x6664626b:
        return static_cast<Fesl::TxnService *>(hub->services[8]);
    case 0x66696c74:
        return static_cast<Fesl::TxnService *>(hub->services[15]);
    case 0x66706c61:
        return static_cast<Fesl::TxnService *>(hub->services[9]);
    case 0x66737973:
        return static_cast<Fesl::TxnService *>(hub->services[6]);
    case 0x6773756d:
        return static_cast<Fesl::TxnService *>(hub->services[10]);
    case 0x706e6f77:
        return static_cast<Fesl::TxnService *>(hub->services[13]);
    case 0x70726573:
        return static_cast<Fesl::TxnService *>(hub->services[14]);
    case 0x72616e6b:
        return static_cast<Fesl::TxnService *>(hub->services[16]);
    case 0x72656370:
        return static_cast<Fesl::TxnService *>(hub->services[17]);
    case 0x786d7367:
        return static_cast<Fesl::TxnService *>(hub->services[7]);
    default:
        return 0;
    }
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
