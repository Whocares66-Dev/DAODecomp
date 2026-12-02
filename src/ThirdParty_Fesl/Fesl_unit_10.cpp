// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <stdio.h>
#include <stdlib.h>
#include "Fesl/FeslUnknown_004235B0.h"
#include "TransactorImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_00440040.h"
#include "ServiceHubImpl.h"

typedef TransactorImpl::Transactions::base_type TransactionVector;

// The transaction vector's destructor is out of line (0x0042ED10).
template <> TransactionVector::~vector();

// ~TransactorImpl inlines the interface destructor, so its vftable and scalar deleting destructor come from here.
// FUNCTION: 0x00423180 Fesl::FeslUnknown_00423180::`scalar deleting destructor'

// Deletes the notifier, clears the list, and destroys the transaction array.
// From src/ThirdParty_Fesl/0x0042EFF0_FUN_0042EFF0.cpp
// FUNCTION: 0x0042EFF0
TransactorImpl::~TransactorImpl()
{
    delete unk33C0;
    unk33C0 = 0;
    list.Clear();
}

// From src/ThirdParty_Fesl/0x0042FB40_FUN_0042FB40.cpp
// FUNCTION: 0x0042FB40 TransactorImpl::`scalar deleting destructor'

// The achievement groups' list clear (FeslUnknown_00440040's list) destroys every group, its award list, each
// award's history and date inline.
namespace Fesl
{
static __forceinline FeslUnknown_00429F00 *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<FeslUnknown_00429F00 *>(service->vf00()) : 0;
}
} // namespace Fesl

__forceinline Fesl::FeslUnknown_00436F30::~FeslUnknown_00436F30()
{
    if (Transactions())
        Transactions()->FUN_0042E390(this);
}

__forceinline Fesl::FeslUnknown_0043AED0::~FeslUnknown_0043AED0()
{
}

__forceinline Fesl::FeslUnknown_00437050::~FeslUnknown_00437050()
{
}

// From src/ThirdParty_Fesl/0x0043F110_FUN_0043F110.cpp
// FUNCTION: 0x0043F110 eastl::ListBase<Fesl::FeslUnknown_00437050, eastl::allocator>::DoClear
template void eastl::ListBase<Fesl::FeslUnknown_00437050, eastl::allocator>::DoClear();
