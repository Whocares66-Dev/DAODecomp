// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/ContainerAllocator.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_00437050.h"
#include "Fesl/FeslUnknown_00437920.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include <new>

struct FeslU03Node
{
    FeslU03Node *next;
    FeslU03Node *prev;
    Fesl::AchievementHistoryEntry value;
};

// Processes records and schedules the resulting callback.
// From src/ThirdParty_Fesl/0x00439160_FUN_00439160.cpp
// FUNCTION: 0x00439160
void Fesl::AchievementGroup::FUN_00439160(Fesl::TxnPacket *owner, int unused)
{
    int result;
    if (!owner->HasError())
    {
        vf0C();
        Fesl::NextChunkReader flag(owner);
        Fesl::AchievementHistoryPacket record;
        if (flag.ReadNextGroupHistory(&record))
        {
            do
            {
                Fesl::AchievementHistoryEntry dest(&record);
                Fesl::FeslUnknown_00436F30 *entry =
                    static_cast<Fesl::FeslUnknown_00436F30 *>(awards.Find(record.text10));
                FeslU03Node *head = reinterpret_cast<FeslU03Node *>(&entry->history.values);
                FeslU03Node *node = (FeslU03Node *)((Fesl::ContainerAllocator *)((char *)head + 8))->Allocate(0x78, 0);
                if (&node->value)
                    new (&node->value) Fesl::AchievementHistoryEntry(dest);
                node->next = head;
                node->prev = head->prev;
                head->prev->next = node;
                head->prev = node;
            } while (flag.ReadNextGroupHistory(&record));
        }
        Fesl::AchievementManagerImpl *manager =
            static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        result = manager->TranslateError(0);
    }
    else
    {
        int code = owner->GetStatus();
        Fesl::AchievementManagerImpl *manager =
            static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        result = manager->TranslateError(code);
    }
    Fesl::AchievementManagerImpl *manager = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
    manager->callbacks.Notify2(
        (Fesl::ListenerList::Callback2)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::vf1C), (int)this, result);
}
