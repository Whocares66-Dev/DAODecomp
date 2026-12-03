// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
// The connection states' requests: each binds its reply handler through a general (two-word) member pointer.
#pragma pointers_to_members(full_generality, multiple_inheritance)
#include "Fesl/ConnectionState13.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/AccountService.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_00431710.h"
#include "Fesl/FeslUnknown_00433760.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <new>

namespace Fesl
{

// FUNCTION: 0x00436920
void ConnectionState13::OnActivate(int value)
{
    const FeslUnknown_00433760 *activation = reinterpret_cast<const FeslUnknown_00433760 *>(value);
    const FeslUnknown_00431710 *source = &(activation ? (activation->type == 7 ? activation : 0) : 0)->record;
    record =
        static_cast<FeslUnknown_00431710 *>(Allocator::GetInstance()->vf07_Allocate(sizeof(FeslUnknown_00431710), 0));
    if (record)
        new (record) FeslUnknown_00431710;
    record->CopyFrom(source);
    int buffer[256];
    TxnPacket request((unsigned char *)buffer, sizeof(buffer));
    static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0])
        ->vf60(&request, source->name, const_cast<const char **>(source->strings), source->stringCount, 4);
    void (ConnectionState13::*method)(TxnPacket *, int) = &ConnectionState13::FUN_004365F0;
    AccountService *account =
        static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->GetService0());
    TransactorImpl *transactor = reinterpret_cast<TransactorImpl *>(account->vf00());
    transactor->FUN_004305B0(&request, MemberCallback(this, method), 0, 10000);
    unk14 = request.GetUnk24();
}

} // namespace Fesl
