// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <Fesl/MemberCallback.h>

// Calls the contextual dispatch routine or falls back to the plain callback.
// FUNCTION: 0x004213E0
void Fesl::MemberCallback::FUN_004213E0(TxnPacket *fields, int status)
{
    if (dispatch)
    {
        dispatch(this, reinterpret_cast<int>(fields), status);
        return;
    }
    if (storage.plain)
        storage.plain(reinterpret_cast<int>(fields), status);
}

// Invokes the bound method with the transaction result.
// FUNCTION: 0x00437B40
void __cdecl FUN_00437B40(Fesl::MemberCallback *callback, int status, int value)
{
    callback->storage.method(callback->receiver, status, value);
}
