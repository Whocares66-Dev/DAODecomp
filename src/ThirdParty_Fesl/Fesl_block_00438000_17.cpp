// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00436F30.h"
#include <EASTL/list.h>

typedef eastl::list<Fesl::AchievementGrant, eastl::allocator> AwardList;
typedef eastl::ListIterator<Fesl::AchievementGrant, const Fesl::AchievementGrant *, const Fesl::AchievementGrant &>
    AwardConstIterator;

// From src/ThirdParty_Fesl/0x0043AB40_FUN_0043AB40.cpp
// Copies a range of linked records before the given position.
// FUNCTION: 0x0043AB40 eastl::list<Fesl::AchievementGrant,eastl::allocator>::DoInsert<eastl::ListIterator<Fesl::AchievementGrant,Fesl::AchievementGrant const *,Fesl::AchievementGrant const &> >
template void AwardList::DoInsert<AwardConstIterator>(eastl::ListNodeBase *pNode, AwardConstIterator first,
                                                      AwardConstIterator last, eastl::false_type);
