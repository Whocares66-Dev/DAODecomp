// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "ServiceHubImpl.h"

namespace Fesl
{
static __forceinline TransactionCanceller *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<TransactionCanceller *>(service->vf00()) : 0;
}

inline AwardHistoryList::~AwardHistoryList()
{
}

inline FeslUnknown_004371B0::~FeslUnknown_004371B0()
{
    if (Transactions())
        Transactions()->CancelByOwner(this);
}
} // namespace Fesl

// Scalar deleting destructor of FeslUnknown_00439280 (vftable 0x00AE5674, base 0x00AE1A0C).
// FUNCTION: 0x00439280 Fesl::AwardHistoryList::`scalar deleting destructor'

// Destroys the nodes in a Fesl list and their nested date nodes.
// From src/ThirdParty_Fesl/0x0043A900_FUN_0043A900.cpp
// FUNCTION: 0x0043A900 eastl::ListBase<Fesl::FeslUnknown_004371B0, eastl::allocator>::DoClear
template void eastl::ListBase<Fesl::FeslUnknown_004371B0, eastl::allocator>::DoClear();
