// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "DirtySDK/TagField.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/MemberCallback.h"
#include "TransactorImpl.h"

extern Fesl::Debug *DAT_00C1D9E8;
extern const char *DAT_00BF148C;
extern const char *DAT_00BF1490;
extern const char *DAT_00BF1494;

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    FUN_0041F960();
}

// FUNCTION: 0x00425450
unsigned __stdcall FUN_00425450(const Fesl::TxnPacket *packet)
{
    return packet->GetFlags() >> 29 & 1;
}

// FUNCTION: 0x00425460
int __stdcall FUN_00425460(Fesl::TxnPacket *packet)
{
    unsigned char *value = packet->Find(DAT_00BF148C);
    if (value != 0)
        return DirtySDK::TagFieldGetNumber((const char *)value, 0);
    return 0;
}

// FUNCTION: 0x004254C0
void __stdcall FUN_004254C0(Fesl::TxnPacket *packet, int value)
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
