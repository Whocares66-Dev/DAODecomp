// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AriesConnection.h"
#include "Fesl/ConnectionStateNotifier.h"
#include "Fesl/ServerInfoImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

// Stores connection details and reports the connection result.
// From src/ThirdParty_Fesl/0x00423460_FUN_00423460.cpp
// FUNCTION: 0x00423460
void ServiceHubImpl::FUN_00423460(short a, int b)
{
    if (b)
    {
        feslFields.address = b;
        feslFields.port = a;
        feslTransactor->stateNotifier->NotifyStateChange(2, 0);
        *reinterpret_cast<bool *>(&b) =
            !static_cast<const Fesl::ServerInfoImpl *>(DAT_00C1DA08->GetServerInfo())->IsSSLDisabled();
        int result = feslConnection->FUN_00426B10(reinterpret_cast<Fesl::FeslAriesAddress *>(&feslFields),
                                                  *reinterpret_cast<bool *>(&b));
        if (!result)
            return;
        b = result;
    }
    else
        b = -203;
    feslTransactor->stateNotifier->NotifyStateChange(0, &b);
}
