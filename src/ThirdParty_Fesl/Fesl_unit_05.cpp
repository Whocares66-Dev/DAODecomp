// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include <EASTL/sort.h>

typedef eastl::list<Fesl::AchievementHistoryEntry> HistoryList;
template <>
template <>
void HistoryList::DoInsert<HistoryList::const_iterator>(eastl::ListNodeBase *, HistoryList::const_iterator,
                                                        HistoryList::const_iterator, eastl::false_type);

typedef bool(__cdecl *GrantOrder)(Fesl::AchievementGrant, Fesl::AchievementGrant);

// Copies the achievement record, including its timestamp and linked entries.
// FUNCTION: 0x00439DA0 Fesl::AchievementGrant::AchievementGrant

// Sorts a linked range of records with a supplied comparison.
// From src/ThirdParty_Fesl/0x0043A630_FUN_0043A630.cpp
// FUNCTION: 0x0043A630 eastl::insertion_sort<eastl::ListIterator<Fesl::AchievementGrant, ...>>
template void eastl::insertion_sort(eastl::list<Fesl::AchievementGrant>::iterator,
                                    eastl::list<Fesl::AchievementGrant>::iterator, GrantOrder);
