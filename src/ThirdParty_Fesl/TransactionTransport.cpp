// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TransactionTransport.h"
#include "Fesl/FeslTransactionTransport.h"
#include "Fesl/TheaterTransactionTransport.h"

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

Fesl::FeslTransactionTransport DAT_00BF1DDC;
Fesl::TheaterTransactionTransport DAT_00BF1DE0;
