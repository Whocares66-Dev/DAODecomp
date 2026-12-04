// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "DirtySDK/TagField.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/TheaterTransactionTransport.h"
#include "TransactorImpl.h"

extern const char *DAT_00BF148C;
extern const char *DAT_00BF1490;
extern const char *DAT_00BF1494;

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    Reset();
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
