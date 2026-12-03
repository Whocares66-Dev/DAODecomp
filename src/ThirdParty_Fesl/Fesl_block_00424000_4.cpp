// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <new>
#include <EASTL/memory.h>
#include "Fesl/TxnPacket.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/MemCheckRequest.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/SystemService.h"
#include "TransactorImpl.h"

typedef eastl::generic_iterator<Fesl::PendingTransaction *, void> TransactionIterator;

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    Reset();
}

// Copies a range of pending transactions into uninitialized storage.
// FUNCTION: 0x00425BC0 eastl::uninitialized_copy_impl<eastl::generic_iterator<Fesl::PendingTransaction *>>
template TransactionIterator eastl::uninitialized_copy_impl<TransactionIterator, TransactionIterator>(
    TransactionIterator, TransactionIterator, TransactionIterator, eastl::false_type);

static __forceinline void NotifyConnected(TransactorImpl *transactor)
{
    transactor->stateNotifier->NotifyStateChange(4, 0);
}

// Sends a memory check result and notifies the listener on the first response.
// FUNCTION: 0x004274A0
void Fesl::SystemService::HandleMemCheck(TxnPacket *response)
{
    if (response->GetStatusValue() == 0)
    {
        MemCheckRequest check(response);
        unsigned char buffer[256];
        TxnPacket fields(buffer, 256);
        fields.Clear();
        fields.SetMessageType(0x66737973);
        fields.SetString("TXN", "MemCheck");
        fields.SetString("result", check.text);
        fields.SetUnk28((unk11 != 0) + 3);
        reinterpret_cast<TransactorImpl *>(vf00())->SendResponse(&fields);
        if (unk10 && !unk11)
            NotifyConnected(reinterpret_cast<TransactorImpl *>(vf00()));
        unk11 = 1;
    }
}
