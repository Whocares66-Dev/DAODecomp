// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AchievementService.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AccountService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/ConnectionState9.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

#pragma pointers_to_members(full_generality, multiple_inheritance)

using namespace Fesl;

// From src/ThirdParty_Fesl/0x00437220_FUN_00437220.cpp
// Builds and sends the award request when the service state is 4 or 5.
// FUNCTION: 0x00437220
void FeslUnknown_004371B0::vf20()
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        int buffer[64];
        TxnPacket request((unsigned char *)buffer, 256);
        const char *names = name;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->EvalAchievementsByGroup(&request, &owner, &names, 1);
        service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        reinterpret_cast<TransactorImpl *>(service->vf00())->Send(&request);
    }
}
