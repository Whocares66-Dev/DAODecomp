// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "Fesl/AchievementService.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428460.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_004328C0.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

#pragma pointers_to_members(full_generality, multiple_inheritance)

using namespace Fesl;

// From src/ThirdParty_Fesl/0x004362D0_FUN_004362D0.cpp
// Initializes a request and submits it to the service with a callback.
// FUNCTION: 0x004362D0
void FeslUnknown_004328C0::FUN_004362D0()
{
    FeslUnknown_0041F960 request;
    static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
        ->vf5C(&request);
    void (FeslUnknown_004328C0::*method)(FeslUnknown_0041F960 *, int) = &FeslUnknown_004328C0::FUN_00435EC0;
    FeslUnknown_00428460 *account =
        static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->GetService0());
    TransactorImpl *transactor = reinterpret_cast<TransactorImpl *>(account->vf00());
    transactor->FUN_004305B0(&request, MemberCallback(this, method), 0, 10000);
}

// From src/ThirdParty_Fesl/0x00437220_FUN_00437220.cpp
// Builds and sends the award request when the service state is 4 or 5.
// FUNCTION: 0x00437220
void FeslUnknown_004371B0::vf28()
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        int buffer[64];
        FeslUnknown_0041F960 request((unsigned char *)buffer, 256);
        const char *names = name;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->FUN_0042BFB0(&request, &owner, &names, 1);
        service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        reinterpret_cast<TransactorImpl *>(service->vf00())->FUN_00430720(&request);
    }
}
