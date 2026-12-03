// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/FeslUnknown_00429F00.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/UserManagerImpl.h"
#include "ServiceHubImpl.h"
#include <string.h>

template <> void eastl::ListBase<Fesl::FeslUnknown_00436F30, eastl::allocator>::DoClear();

namespace Fesl
{
static __forceinline FeslUnknown_00429F00 *Transactions()
{
    AchievementService *service = static_cast<AchievementService *>(DAT_00C1D9E4->GetService1());
    return service ? reinterpret_cast<FeslUnknown_00429F00 *>(service->vf00()) : 0;
}

__forceinline FeslUnknown_00436F30::FeslUnknown_00436F30()
{
    key[0] = 0;
    name[0] = 0;
    count = 0;
}

__forceinline FeslUnknown_00436F30::~FeslUnknown_00436F30()
{
    if (Transactions())
        Transactions()->FUN_0042E390(this);
}

template <class EntryMap, class AwardList>
static __forceinline void AppendGroupEntries(GroupMap::iterator group, EntryMap *, AwardList &out)
{
    for (typename EntryMap::iterator entry = group->second.entries.begin(); entry != group->second.entries.end();)
    {
        FeslUnknown_00436F30 data;
        if (!entry->second.name)
            data.key[0] = 0;
        else
            strncpy(data.key, entry->second.name, 32);
        if (!entry->second.key)
            data.name[0] = 0;
        else
            strncpy(data.name, entry->second.key, 32);
        data.count = entry->second.unk64;
        if (FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4))
        {
            UserManagerImpl *users = static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
            data.owner =
                AchievementService::Owner(static_cast<FeslUnknown_0041E270 *>(users->FUN_004431A0())->GetUnk88());
        }
        if (&entry->second.date)
            data.date = entry->second.date;
        out.push_back(data);
        ++entry;
    }
}

// Rebuilds the list from the entries in each group.
// From src/ThirdParty_Fesl/0x0043B390_FUN_0043B390.cpp
// FUNCTION: 0x0043B390
void AchievementManagerImpl::FUN_0043B390()
{
    granted.values.clear();
    for (GroupMap::iterator group = groups.begin(); group != groups.end(); ++group)
    {
        if (group->second.unk3C != 1)
            AppendGroupEntries(group, &group->second.entries, granted.values);
    }
}
} // namespace Fesl
