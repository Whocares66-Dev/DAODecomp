// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/ContainerAllocator.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include <EASTL/allocator.h>
#include <new>
#include "dao_vc8_intrin.h"

struct Links
{
    Links *next;
    Links *prev;
};

struct FeslHistoryNode
{
    Links links;
    Fesl::AchievementHistoryEntry value;
};

struct HistoryList
{
    Links head;
    Fesl::ContainerAllocator allocator;
};

// From src/ThirdParty_Fesl/0x00439050_FUN_00439050.cpp
// Appends the response's history entries and notifies listeners of the mapped
// status.
// FUNCTION: 0x00439050
void Fesl::AchievementGrant::FUN_00439050(Fesl::TxnPacket *owner, int unused)
{
    if (!owner->HasError())
    {
        Fesl::NextChunkReader flag(owner);
        Fesl::AchievementHistoryPacket record;
        if (flag.ReadNextHistory(&record))
        {
            HistoryList *list = reinterpret_cast<HistoryList *>(&history.values);
            Fesl::ContainerAllocator *allocator = &list->allocator;
            do
            {
                Fesl::AchievementHistoryEntry entry(&record);
                FeslHistoryNode *node = static_cast<FeslHistoryNode *>(allocator->Allocate(sizeof(FeslHistoryNode), 0));
                if (&node->value)
                    new (&node->value) Fesl::AchievementHistoryEntry(entry);

                node->links.next = &list->head;
                node->links.prev = list->head.prev;
                list->head.prev->next = &node->links;
                list->head.prev = &node->links;
            } while (flag.ReadNextHistory(&record));
        }

        Fesl::AchievementManagerImpl *result = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int status = result->TranslateError(0);
        result = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        result->callbacks.Notify2(
            (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf10), (int)this,
            status);
    }
    else
    {
        int status = owner->GetStatus();
        Fesl::AchievementManagerImpl *result = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        status = result->TranslateError(status);
        result = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        result->callbacks.Notify2(
            (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf10), (int)this,
            status);
    }
}

// From src/ThirdParty_Fesl/0x0043A570_FUN_0043A570.cpp
// The out-of-line default constructor; the base part (string map, name, display name) is inline.
__forceinline Fesl::AttributedRecord::AttributedRecord()
{
    *name = 0;
    displayName = 0;
}

// FUNCTION: 0x0043A570
inline __declspec(noinline) Fesl::AchievementDefinitionEntry::AchievementDefinitionEntry()
{
    *key = 0;
    points = -1;
    awardIndex = -1;
    count = 0;
    binary = false;
}

void EmitAchievementDefinitionEntryCtor(void *p)
{
    new (p) Fesl::AchievementDefinitionEntry();
}
