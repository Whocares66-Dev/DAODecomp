// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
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
#include "Fesl/UserManagerImpl.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include <EASTL/list.h>

#pragma pointers_to_members(full_generality, multiple_inheritance)

using namespace Fesl;

struct FeslRecordHeader
{
    int a, b, c, d;
};
struct FeslRecordBlock
{
    int x[8];
};
struct FeslRecord
{
    FeslRecordHeader hdr;
    Fesl::FeslDateTime date;
    int value;
    FeslRecordBlock first, second;
    FeslRecord(const FeslRecord &);
    FeslRecord &operator=(const FeslRecord &);
};
typedef eastl::ListNode<FeslRecord> RecordListNode;
struct InlineRecord
{
    FeslRecordHeader hdr;
    Fesl::FeslDateTime date;
    int value;
    FeslRecordBlock first, second;
};
typedef bool(__cdecl *Compare)(InlineRecord, FeslRecord);

static __forceinline bool IsUserId(__int64 id, const FeslUnknown_0041E270 *user)
{
    return id == user->GetUnk88();
}

// From src/ThirdParty_Fesl/0x00436F30_FUN_00436F30.cpp
// Checks the current state and compares the stored identifier.
// FUNCTION: 0x00436F30
bool FeslUnknown_00436F30::FUN_00436F30()
{
    return FUN_0041E260() && (FUN_0041E260()->GetConnectionState() == 5 || FUN_0041E260()->GetConnectionState() == 4) &&
           IsUserId(owner.id, static_cast<FeslUnknown_0041E270 *>(
                                  static_cast<UserManagerImpl *>(DAT_00C1D9E4->GetManager5())->FUN_004431A0()));
}

// From src/ThirdParty_Fesl/0x00437F20_FUN_00437F20.cpp
// Sorts records in a linked range using the supplied comparison.
// FUNCTION: 0x00437F20
void FUN_00437F20(RecordListNode *first, RecordListNode *last, Compare compare)
{
    if (first != last)
    {
        for (RecordListNode *i = static_cast<RecordListNode *>(first->mpNext); i != last;
             i = static_cast<RecordListNode *>(i->mpNext))
        {
            FeslRecord temp(i->mValue);
            RecordListNode *p = i;
            RecordListNode *prev = static_cast<RecordListNode *>(i->mpPrev);
            while (p != first && compare(*(InlineRecord *)&temp, prev->mValue))
            {
                p->mValue = prev->mValue;
                p = static_cast<RecordListNode *>(p->mpPrev);
                prev = static_cast<RecordListNode *>(prev->mpPrev);
            }
            p->mValue = temp;
        }
    }
}
