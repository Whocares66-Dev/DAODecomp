// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <new>
#include <EASTL/memory.h>
#include "Fesl/TxnPacket.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/MemCheckRequest.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/SystemService.h"
#include "TransactorImpl.h"

typedef eastl::generic_iterator<Fesl::PendingTransaction *, void> TransactionIterator;

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

__forceinline Fesl::TxnPacket::~TxnPacket()
{
    FUN_0041F960();
}

// Copies a range of pending transactions into uninitialized storage.
// FUNCTION: 0x00425BC0 eastl::uninitialized_copy_impl<eastl::generic_iterator<Fesl::PendingTransaction *>>
template TransactionIterator eastl::uninitialized_copy_impl<TransactionIterator, TransactionIterator>(
    TransactionIterator, TransactionIterator, TransactionIterator, eastl::false_type);

static __forceinline void NotifyConnected(TransactorImpl *transactor)
{
    transactor->unk33C0->FUN_00423500(4, 0);
}

// Sends a memory check result and notifies the listener on the first response.
// FUNCTION: 0x004274A0
void Fesl::SystemService::FUN_004274A0(TxnPacket *response)
{
    if (response->GetStatusValue() == 0)
    {
        MemCheckRequest check(response);
        unsigned char buffer[256];
        TxnPacket fields(buffer, 256);
        fields.FUN_0041FE20();
        fields.SetMessageType(0x66737973);
        fields.FUN_00424690("TXN", "MemCheck");
        fields.FUN_00424690("result", check.text);
        fields.SetUnk28((unk11 != 0) + 3);
        reinterpret_cast<TransactorImpl *>(vf00())->FUN_00430A30(&fields);
        if (unk10 && !unk11)
            NotifyConnected(reinterpret_cast<TransactorImpl *>(vf00()));
        unk11 = 1;
    }
}
