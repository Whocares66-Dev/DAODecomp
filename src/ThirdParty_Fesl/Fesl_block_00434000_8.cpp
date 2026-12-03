// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <string.h>
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_0041E270.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AccountService.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/ConnectionStateMachine.h"
#include "Fesl/ConnectionState10.h"
#include "Fesl/ConnectionState12.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_004371B0.h"
#include "Fesl/UserManagerImpl.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>
#include <EASTL/sort.h>

#pragma pointers_to_members(full_generality, multiple_inheritance)

using namespace Fesl;

static __forceinline bool IsUserId(__int64 id, const UserInfo *user)
{
    return id == user->GetUnk88();
}

// From src/ThirdParty_Fesl/0x00436F30_FUN_00436F30.cpp
// Checks the current state and compares the stored identifier.
// FUNCTION: 0x00436F30
bool FeslUnknown_00436F30::IsOffline()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4) &&
           IsUserId(owner.id, static_cast<UserInfo *>(
                                  static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5())->GetCurrentUser()));
}

struct InlineAwardHistoryRecord
{
    AchievementService::Owner owner;
    FeslDateTime date;
    int count;
    char name[32], group[32];
};

typedef eastl::list<Fesl::AwardHistoryRecord>::iterator RecordIterator;
typedef bool(__cdecl *RecordOrder)(Fesl::AwardHistoryRecord, Fesl::AwardHistoryRecord);
typedef bool(__cdecl *InlineRecordOrder)(InlineAwardHistoryRecord, Fesl::AwardHistoryRecord);

// From src/ThirdParty_Fesl/0x00437F20_FUN_00437F20.cpp
// Sorts records in a linked range using the supplied comparison.
// FUNCTION: 0x00437F20 eastl::insertion_sort
template <> void eastl::insertion_sort(RecordIterator first, RecordIterator last, RecordOrder compare)
{
    typedef eastl::ListNode<Fesl::AwardHistoryRecord> RecordListNode;
    RecordListNode *firstNode = static_cast<RecordListNode *>(first.mpNode);
    RecordListNode *lastNode = static_cast<RecordListNode *>(last.mpNode);
    if (firstNode != lastNode)
    {
        for (RecordListNode *i = static_cast<RecordListNode *>(firstNode->mpNext); i != lastNode;
             i = static_cast<RecordListNode *>(i->mpNext))
        {
            Fesl::AwardHistoryRecord temp(i->mValue);
            RecordListNode *p = i;
            RecordListNode *prev = static_cast<RecordListNode *>(i->mpPrev);
            while (p != firstNode && reinterpret_cast<InlineRecordOrder>(compare)(
                                         *reinterpret_cast<InlineAwardHistoryRecord *>(&temp), prev->mValue))
            {
                p->mValue = prev->mValue;
                p = static_cast<RecordListNode *>(p->mpPrev);
                prev = static_cast<RecordListNode *>(prev->mpPrev);
            }
            p->mValue = temp;
        }
    }
}
