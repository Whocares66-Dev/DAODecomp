// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00437050.h"
#include <string.h>

typedef eastl::list<Fesl::FeslUnknown_00436F30> AwardList;
template <>
template <>
void AwardList::DoInsert<AwardList::const_iterator>(eastl::ListNodeBase *, AwardList::const_iterator,
                                                    AwardList::const_iterator, eastl::false_type);
template <> void eastl::ListBase<Fesl::AchievementGroup, eastl::allocator>::DoClear();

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

// Rebuilds the achievement groups from the current records.
// From src/ThirdParty_Fesl/0x0043FB30_FUN_0043FB30.cpp
// FUNCTION: 0x0043FB30
void Fesl::AchievementManagerImpl::RebuildGroupList()
{
    groupList.values.clear();
    for (GroupMap::iterator it = groups.begin(); it != groups.end(); ++it)
    {
        if (it->second.indexed != 1)
        {
            do
            {
                Fesl::AchievementGroup value;
                if (it->second.name == 0)
                    value.name[0] = 0;
                else
                    strncpy(value.name, it->second.name, 32);
                groupList.values.push_back(value);
            } while (false);
        }
    }
}
