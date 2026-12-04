// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <string.h>
#include <stdio.h>
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/SystemService.h"
#include "TransactorImpl.h"

// FUNCTION: 0x00424F10
int TransactorImpl::FUN_00424F10(const Fesl::TxnPacket &other)
{
    unsigned length = strlen(other.GetData()) + 1;
    Fesl::TxnPacket *copy = static_cast<Fesl::TxnPacket *>(list.Append(length + sizeof(Fesl::TxnPacket)));
    *copy = other;
    char *text = reinterpret_cast<char *>(copy + 1);
    copy->AttachBuffer(text);
    strncpy(text, other.GetData(), length);
    return 0;
}

// FUNCTION: 0x00427480
void __cdecl FUN_00427480(void *value, void *context)
{
    static_cast<Fesl::SystemService *>(context)->HandlePing(value);
}
