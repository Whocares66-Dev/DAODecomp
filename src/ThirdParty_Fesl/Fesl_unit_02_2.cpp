// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#pragma pointers_to_members(full_generality, multiple_inheritance)
#include "Fesl/ConnectionState11.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/ConnectionSession.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/AccountService.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

namespace Fesl
{

// Starts a Fesl request for the supplied input.
// From src/ThirdParty_Fesl/0x00436020_FUN_00436020.cpp
// FUNCTION: 0x00436020
void ConnectionState11::FUN_00436020(const AccountInfo *account, char flag)
{
    if (!pendingRequestId)
    {
        TxnPacket request;
        flag1A = flag;
        if (account != static_cast<ConnectionStateMachine *>(dispatcher)->session->account)
            *static_cast<ConnectionStateMachine *>(dispatcher)->session->account = *account;
        FeslDate dob(account->birthDate);
        AccountService *service =
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0]);
        service->vf50(&request, account->name, account->password, *reinterpret_cast<const bool *>(&account->flag33C),
                      *reinterpret_cast<const bool *>(&account->flag33D), account->textA0, &dob, 0, 0, 1, 0, 0, 0, 0,
                      account->text128, account->country, account->language,
                      static_cast<ConnectionStateMachine *>(dispatcher)->tosVersion[0]
                          ? static_cast<ConnectionStateMachine *>(dispatcher)->tosVersion
                          : 0);
        void (ConnectionState11::*method)(TxnPacket *, int) = &ConnectionState11::FUN_00435620;
        int zero = 0;
        AccountService *accountService =
            static_cast<AccountService *>(static_cast<ConnectionStateMachine *>(dispatcher)->hub->services[0]);
        reinterpret_cast<TransactorImpl *>(accountService->vf00())->FUN_00433700(&request, this, method, zero, 20000);
        pendingRequestId = request.GetUnk24();
    }
}

} // namespace Fesl
