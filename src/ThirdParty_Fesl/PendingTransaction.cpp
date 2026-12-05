// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/PendingTransaction.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TxnPacket.h"

static __forceinline void Dispatch(Fesl::MemberCallback *callback, int value, int context)
{
    if (callback->dispatch)
        callback->dispatch(callback, value, context);
    else if (callback->storage.plain)
        callback->storage.plain(value, context);
}

static __forceinline void DispatchStatus(Fesl::MemberCallback *cb, Fesl::TxnPacket *value, void *data, int extra)
{
    if (cb->statusDispatch)
        cb->statusDispatch(cb, value, data, extra);
    else if (cb->storage.statusPlain)
        cb->storage.statusPlain(value, data, extra);
}

// FUNCTION: 0x0041D460
bool Fesl::PendingTransaction::HasCallback() const
{
    return callback.dispatch != 0 || callback.storage.words[0] != 0 ? 1 : 0;
}

// FUNCTION: 0x0041D480
bool Fesl::PendingTransaction::HasStatusCallback() const
{
    return statusCallback.dispatch != 0 || statusCallback.storage.words[0] != 0;
}

// FUNCTION: 0x00422640
void Fesl::PendingTransaction::Invoke(TxnPacket *response)
{
    Dispatch(&callback, reinterpret_cast<int>(response), reinterpret_cast<int>(context));
}

// Invokes the registered callback, or its fallback, with the object's data.
// FUNCTION: 0x00422670
void Fesl::PendingTransaction::InvokeStatusCallback(TxnPacket *value)
{
    DispatchStatus(&statusCallback, value, payload, payloadSize);
}

// FUNCTION: 0x00426F60
Fesl::PendingTransaction::~PendingTransaction()
{
    Reset();
}
