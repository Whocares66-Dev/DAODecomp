// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementService.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/MemberCallback.h"
#include "Fesl/Transactor.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include <EASTL/fixed_map.h>
#include <EASTL/list.h>
#include <string.h>

typedef eastl::list<Fesl::AchievementHistoryEntry> HistoryList;
typedef eastl::fixed_map<Fesl::FeslUnknown_00436F30 *, int, 50, true> ErrorMap;
typedef ErrorMap::base_type::base_type ErrorTree;

template <> void eastl::ListBase<Fesl::AchievementHistoryEntry, eastl::allocator>::DoClear();
template <> void eastl::ListBase<Fesl::AwardHistoryRecord, eastl::allocator>::DoClear();
template <> ErrorTree::rbtree(const allocator_type &);

bool FUN_00436E80();

struct FeslObjectImpl
{
    void FUN_00438C30(Fesl::TxnPacket *, int);
};

// From src/ThirdParty_Fesl/0x00438740_FUN_00438740.cpp
// FUNCTION: 0x00438740 eastl::list<Fesl::AchievementHistoryEntry>::DoInsert
template void HistoryList::DoInsert<HistoryList::const_iterator>(eastl::ListNodeBase *, HistoryList::const_iterator,
                                                                 HistoryList::const_iterator, eastl::false_type);

// From src/ThirdParty_Fesl/0x00439030_FUN_00439030.cpp
// FUNCTION: 0x00439030
void Fesl::FeslUnknown_00436F30::vf2C()
{
    history.values.clear();
}

// From src/ThirdParty_Fesl/0x00439350_FUN_00439350.cpp
// FUNCTION: 0x00439350
void Fesl::FeslUnknown_004371B0::vf2C(int arg)
{
    history.values.clear();
    int buffer[64];
    TxnPacket fields((unsigned char *)buffer, 256);
    const char *p = name;
    static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())
        ->GetAchievementHistoriesByGroup(&fields, &owner, &p, 1, reinterpret_cast<AchievementService::DateRange *>(arg),
                                         0);
    Transactor *service =
        reinterpret_cast<Transactor *>(static_cast<AchievementService *>(DAT_00C1D9E4->GetService1())->vf00());
    void (FeslObjectImpl::*method)(TxnPacket *, int) = &FeslObjectImpl::FUN_00438C30;
    service->SendWithCallback(&fields, MemberCallback(FUN_00437B40, this, &method, sizeof(method)), 0, 10000);
}

// From src/ThirdParty_Fesl/0x00439420_FUN_00439420.cpp
// FUNCTION: 0x00439420 eastl::fixed_map<Fesl::FeslUnknown_00436F30 *,int,50,1,eastl::less<Fesl::FeslUnknown_00436F30 *>,eastl::allocator>::fixed_map
template ErrorMap::fixed_map();

// From src/ThirdParty_Fesl/0x0043B950_FUN_0043B950.cpp
// FUNCTION: 0x0043B950
void *Fesl::AchievementManagerImpl::PrimarySlot34(const char *s)
{
    if (s && *s && FUN_00436E80())
    {
        if (static_cast<int>(awards.Count()) <= 0)
            FUN_0043B6F0();
        return awards.Find(s);
    }
    return 0;
}
