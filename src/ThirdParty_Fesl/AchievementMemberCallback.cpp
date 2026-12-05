// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/MemberCallback.h"

// Invokes the bound method with the transaction result.
// FUNCTION: 0x00437B40
void __cdecl FUN_00437B40(Fesl::MemberCallback *callback, int status, int value)
{
    callback->storage.method(callback->receiver, status, value);
}
