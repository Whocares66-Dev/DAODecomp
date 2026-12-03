// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/ListenerSlot.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>
#include <EASTL/string.h>

typedef eastl::list<Fesl::FeslUnknown_00437920> HistoryList;
template <> HistoryList::iterator HistoryList::erase(iterator, iterator);
template <>
template <>
void HistoryList::DoInsert(eastl::ListNodeBase *, const_iterator, const_iterator, eastl::false_type);

// FUNCTION: 0x00438DF0 eastl::list<Fesl::FeslUnknown_00437920>::operator=
template HistoryList &HistoryList::operator=(const HistoryList &);

template <> void eastl::string::RangeInitialize(const char *, const char *);
template <> bool eastl::operator<(const eastl::string &, const eastl::string &);
template <>
Fesl::GroupMap::iterator eastl::lower_bound(Fesl::GroupMap::iterator, Fesl::GroupMap::iterator, const eastl::string &,
                                            Fesl::GroupMap::value_compare);

// The group lookup reads the end of the storage once, before the search.
template <> inline Fesl::GroupMap::iterator Fesl::GroupMap::find(const eastl::string &key)
{
    const iterator last = mpEnd;
    const iterator lower = eastl::lower_bound(mpBegin, last, key, mValueCompare);
    iterator upper(lower);
    if (lower != last && !mValueCompare(key, *lower))
        ++upper;
    return lower != upper ? lower : last;
}

// 0x004320B0 forwards to the listener's slot 7 (two arguments; the listener header names it vf1C()).

namespace Fesl
{
typedef void (FeslUnknown_00437050::*GroupCompletion)(TxnPacket *, int);
static __forceinline MemberCallback GroupCallback(FeslUnknown_00437050 *group, GroupCompletion method)
{
    MemberCallback callback;
    callback.Init(FUN_00437B40, group, &method, sizeof(method));
    return callback;
}

// Requests the group's awards for the active user, or reports the offline state to the listeners.
// FUNCTION: 0x004397C0
void FeslUnknown_00437050::vf18(AchievementService::DateRange *range)
{
    bool ready = false;
    if (FUN_0041E260())
    {
        if (FUN_0041E260()->GetConnectionState() == 5)
            ready = true;
        else if (FUN_0041E260()->GetConnectionState() == 4)
            ready = true;
    }
    if (!ready)
    {
        AchievementManagerImpl *manager = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int error = manager->FUN_00437650(-707);
        AchievementManagerImpl *listeners = static_cast<AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        listeners->callbacks.FUN_00437E20(
            (ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf1C), (int)this, error);
        return;
    }
    int buffer[64];
    TxnPacket request((unsigned char *)buffer, 256);
    const char *names = name;
    AchievementService::Owner owner;
    UserManagerImpl *users = static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5());
    owner.id = static_cast<FeslUnknown_0041E270 *>(users->FUN_004431A0())->GetUnk88();
    owner.type = 1;
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->FUN_0042BD30(&request, &owner, &names, 1, range, 0);
    TransactorImpl *dispatcher =
        reinterpret_cast<TransactorImpl *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
    dispatcher->FUN_004305B0(&request, GroupCallback(this, &FeslUnknown_00437050::FUN_00439160), 0, 10000);
}

// Finds an achievement group by its key.
// FUNCTION: 0x00439C00
FeslUnknown_0043C330 *AchievementManagerImpl::FUN_00439C00(const char *group)
{
    eastl::string key(group);
    GroupMap::iterator it = groups.find(key);
    if (it == groups.end())
        return 0;
    return &it->second;
}
} // namespace Fesl
