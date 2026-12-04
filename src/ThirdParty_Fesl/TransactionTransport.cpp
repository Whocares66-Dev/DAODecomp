// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/TransactionTransport.h"

// FUNCTION: 0x0041E290 Fesl::TransactionTransport::`scalar deleting destructor'
Fesl::TransactionTransport::~TransactionTransport()
{
}

bool Fesl::TransactionTransport::vf10(int, int, int)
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
