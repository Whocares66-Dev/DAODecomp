#include "TransactorImpl.h"
#include "ServiceHubImpl.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041E810.h"
#include "Fesl/FeslUnknown_00422640.h"
#include "Fesl/FeslUnknown_004235B0.h"

extern Fesl::Debug *DAT_00C1D9E8;
extern Fesl::FeslUnknown_0041E860 DAT_00BF1DD4;

// From src/ThirdParty_Fesl/0x00420820_FUN_00420820.cpp
// FUNCTION: 0x00420820
void TransactorImpl::OnConnected()
{
    DAT_00C1D9E8->Write("conn made\n");
    unk33C0->FUN_00423500(3, 0);
}

// From src/ThirdParty_Fesl/0x004209F0_FUN_004209F0.cpp
// Sets the transaction's deadline and keeps the earliest one.
// FUNCTION: 0x004209F0
void TransactorImpl::FUN_004209F0(Fesl::FeslUnknown_00422640 *transaction, unsigned delay)
{
    Fesl::FeslUnknown_0041E810 &clock = DAT_00BF1DD4;
    unsigned now = clock.GetTickCount();
    transaction->unk50 = now + delay;
    if (!deadline || transaction->unk50 < deadline)
        deadline = transaction->unk50;
}

// From src/ThirdParty_Fesl/0x00420A70_FUN_00420A70.cpp
// Slot 5 of both transaction transports (vftables 0x00AE2770 and 0x00AE279C): the hub's service 18 handles the packet.
// FUNCTION: 0x00420A70
void *__stdcall FUN_00420A70(ServiceHubImpl *hub, Fesl::FeslUnknown_0041F960 *)
{
    return hub->services[18];
}
