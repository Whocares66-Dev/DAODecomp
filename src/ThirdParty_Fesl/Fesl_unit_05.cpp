// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include <EASTL/sort.h>

namespace Fesl
{
static __forceinline TransactionCanceller *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<TransactionCanceller *>(service->vf00()) : 0;
}

__forceinline FeslUnknown_00436F30::~FeslUnknown_00436F30()
{
    if (Transactions())
        Transactions()->CancelByOwner(this);
}
} // namespace Fesl

typedef eastl::list<Fesl::AchievementHistoryEntry> HistoryList;
template <>
template <>
void HistoryList::DoInsert<HistoryList::const_iterator>(eastl::ListNodeBase *, HistoryList::const_iterator,
                                                        HistoryList::const_iterator, eastl::false_type);

typedef bool(__cdecl *GrantOrder)(Fesl::FeslUnknown_00436F30, Fesl::FeslUnknown_00436F30);

// Copies the achievement record, including its timestamp and linked entries.
// FUNCTION: 0x00439DA0 Fesl::FeslUnknown_00436F30::FeslUnknown_00436F30

// Sorts a linked range of records with a supplied comparison.
// From src/ThirdParty_Fesl/0x0043A630_FUN_0043A630.cpp
// FUNCTION: 0x0043A630 eastl::insertion_sort<eastl::ListIterator<Fesl::FeslUnknown_00436F30, ...>>
template void eastl::insertion_sort(eastl::list<Fesl::FeslUnknown_00436F30>::iterator,
                                    eastl::list<Fesl::FeslUnknown_00436F30>::iterator, GrantOrder);
