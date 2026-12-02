// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include <string.h>
#include "Fesl/AchievementService.h"
#include "Fesl/Allocator.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00428460.h"
#include "Fesl/FeslUnknown_00431710.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_004337B0.h"
#include "Fesl/FeslUnknown_00437630.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

// The sort comparison reads the date at +0x10 of each history entry.
struct FeslHistoryEntry
{
    int pad[4];
    Fesl::FeslDateTime date;
};

#pragma pointers_to_members(full_generality, multiple_inheritance)

using namespace Fesl;

// From src/ThirdParty_Fesl/0x00435730_FUN_00435730.cpp
// Copies a record and submits a request with a callback.
// FUNCTION: 0x00435730
void FeslUnknown_004337B0::FUN_00435730(const FeslUnknown_00431710 *source)
{
    int buffer[32];
    FeslUnknown_0041F960 request((unsigned char *)buffer, 128);
    FeslUnknown_00431710 *allocated =
        static_cast<FeslUnknown_00431710 *>(Allocator::GetInstance()->vf07_Allocate(sizeof(FeslUnknown_00431710), 0));
    record = allocated;
    if (allocated)
        new (allocated) FeslUnknown_00431710;
    record->CopyFrom(source);
    static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->services[0])
        ->vf54(&request, const_cast<char *>(source->name));
    void (FeslUnknown_004337B0::*method)(FeslUnknown_0041F960 *, int) = &FeslUnknown_004337B0::FUN_00434880;
    FeslUnknown_00428460 *account =
        static_cast<FeslUnknown_00428460 *>(static_cast<FeslUnknown_00431AA0 *>(dispatcher)->hub->GetService0());
    TransactorImpl *transactor = reinterpret_cast<TransactorImpl *>(account->vf00());
    transactor->FUN_004305B0(&request, MemberCallback(this, method), 0, 10000);
    recordTransaction = request.GetUnk24();
}

// From src/ThirdParty_Fesl/0x00437500_FUN_00437500.cpp
// Compares and then tests the objects embedded at +0x10.
// FUNCTION: 0x00437500
int FUN_00437500(void *second, void *first)
{
    const Fesl::FeslDateTime &a = ((const FeslHistoryEntry *)first)->date;
    const Fesl::FeslDateTime &b = ((const FeslHistoryEntry *)second)->date;
    if (b < a)
        return -1;
    return !(b == a);
}

// From src/ThirdParty_Fesl/0x00437870_FUN_00437870.cpp
// Sends a request through the service when the connection is in an accepted
// state.
// FUNCTION: 0x00437870
void FeslUnknown_00437630::PrimarySlot60(int a, int b, int c)
{
    if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
    {
        FeslUnknown_0041F960 request;
        AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        service->FUN_0042BFB0(&request, reinterpret_cast<const AchievementService::Owner *>(a),
                              reinterpret_cast<const char **>(b), c);
        service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
        reinterpret_cast<TransactorImpl *>(service->vf00())->FUN_00430720(&request);
    }
}
