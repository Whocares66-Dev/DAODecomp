#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/FeslUnknown_00422640.h"
#include "Fesl/FeslUnknown_00426A80.h"
#include "Fesl/FeslUnknown_00427EC0.h"
#include "Fesl/FeslUnknown_00431180.h"
#include "Fesl/FeslUnknown_00442710.h"
#include "Fesl/FeslUnknown_0041F700.h"

// From src/ThirdParty_Fesl/0x0041D480_FUN_0041D480.cpp
// FUNCTION: 0x0041D480
int Fesl::FeslUnknown_00422640::HasStatusCallback() const
{
    if (statusCallback.dispatch == 0 && statusCallback.storage.words[0] == 0)
        return 0;
    return 1;
}

// From src/ThirdParty_Fesl/0x0041E330_FUN_0041E330.cpp
// Removes the transactor's idle listener and releases the transactor, the transport and the lookup manager.
// FUNCTION: 0x0041E330
void ServiceHubImpl::FUN_0041E330()
{
    if (unkDC)
    {
        RemoveListener(unkE0);
        delete unkE0;
        unkE0 = 0;
        delete unkDC;
        unkDC = 0;
        delete unk04;
        unk04 = 0;
    }
}

// From src/ThirdParty_Fesl/0x0041F700_FUN_0041F700.cpp
// Tears down the core services (chunk, account, user manager).
// FUNCTION: 0x0041F700
void Fesl::FeslUnknown_0041F700::Shutdown()
{
    DAT_00C1D9E4->FUN_0041E330();
    FeslUnknown_00442710 *&manager = reinterpret_cast<FeslUnknown_00442710 *&>(DAT_00C1D9E4->managers[5]);
    if (manager)
        delete manager;
    manager = 0;
    FeslUnknown_00431180 *&account = reinterpret_cast<FeslUnknown_00431180 *&>(DAT_00C1D9E4->services[0]);
    if (account)
        delete account;
    account = 0;
    FeslUnknown_00431180 *&chunk = reinterpret_cast<FeslUnknown_00431180 *&>(DAT_00C1D9E4->services[4]);
    if (chunk)
        delete chunk;
    chunk = 0;
    FeslUnknown_00431180 *&system = reinterpret_cast<FeslUnknown_00431180 *&>(DAT_00C1D9E4->services[6]);
    if (system)
        delete system;
    system = 0;
}
