// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <new>
#include <string.h>
#include "Fesl/AchievementService.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AccountService.h"
#include "Fesl/NameRequest.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

#pragma pointers_to_members(full_generality, multiple_inheritance)

using namespace Fesl;

// From src/ThirdParty_Fesl/0x00437500_FUN_00437500.cpp
// Compares and then tests the objects embedded at +0x10.
// FUNCTION: 0x00437500
int FUN_00437500(const Fesl::AchievementHistoryEntry *second, const Fesl::AchievementHistoryEntry *first)
{
    const Fesl::FeslDateTime &a = first->from;
    const Fesl::FeslDateTime &b = second->from;
    if (b < a)
        return -1;
    return !(b == a);
}

// From src/ThirdParty_Fesl/0x00437870_FUN_00437870.cpp
// Sends a request through the service when the connection is in an accepted
// state.
// FUNCTION: 0x00437870
void AchievementManagerImpl::PrimarySlot60(const AchievementService::Owner *owner, const char **names, unsigned count)
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        TxnPacket request;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->EvalAchievementsByGroup(&request, owner, names, count);
        service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->vf00()->Send(&request);
    }
}
