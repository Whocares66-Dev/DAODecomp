// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/HostResolverImpl.h"
#include "Fesl/FeslUnknown_00431180.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/CoreServicesRegistration.h"

// From src/ThirdParty_Fesl/0x0041D480_FUN_0041D480.cpp
// FUNCTION: 0x0041D480
bool Fesl::PendingTransaction::HasStatusCallback() const
{
    return statusCallback.dispatch != 0 || statusCallback.storage.words[0] != 0;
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

