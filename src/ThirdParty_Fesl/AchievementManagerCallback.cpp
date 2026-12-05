// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/AchievementRecordReader.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include <string.h>

// The award's default constructor as the achievement units expand it.
__forceinline Fesl::AchievementGrant::AchievementGrant()
{
    key[0] = 0;
    name[0] = 0;
    count = 0;
}

int FUN_0041E7B0(int type, int key, const char *text);

struct AchievementManagerCallbacks : Fesl::AchievementManagerImpl
{
    void FUN_0043BBD0(Fesl::TxnPacket *owner, int unused);
};

static __forceinline Fesl::AchievementDefinitionEntry *FindDefinition(Fesl::GroupMap &groups, const char *key)
{
    Fesl::GroupMap::iterator it = groups.begin();
    Fesl::GroupMap::iterator end = groups.end();
    for (; it != end; ++it)
    {
        Fesl::AchievementDefinitionEntry *found = it->second.FindEntry(key);
        if (found)
            return found;
    }
    return 0;
}

// Copies response achievements into the pending list and queues completion.
// From src/ThirdParty_Fesl/0x0043BBD0_FUN_0043BBD0.cpp
// FUNCTION: 0x0043BBD0
void AchievementManagerCallbacks::FUN_0043BBD0(Fesl::TxnPacket *owner, int unused)
{
    if (!owner->HasError())
    {
        Fesl::NextChunkReader chunks(owner);
        // The achievement records are read through the shared record walk (0x004263A0) over the chunk reader.
        Fesl::AchievementRecordReader &iterator = reinterpret_cast<Fesl::AchievementRecordReader &>(chunks);
        Fesl::AchievementRecord achievement;
        while (iterator.ReadNextAchievement(&achievement))
        {
            Fesl::AchievementGrant record;
            strncpy(record.name, achievement.name, 32);
            Fesl::AchievementDefinitionEntry *found = FindDefinition(groups, achievement.name);
            if (found)
            {
                const char *name = found->name;
                if (name == 0)
                    record.key[0] = 0;
                else
                    strncpy(record.key, name, 32);
                record.count = achievement.count;
                record.owner = achievement.owner;
                record.date = achievement.date;
                ownedGrants.values.push_back(record);
            }
        }
        if (!ownedGrants.Count())
            FUN_0041E7B0(0x41434849, 0x45564e5a, 0);
        Fesl::AchievementManagerImpl *errors = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            errors->TranslateError(0));
    }
    else
    {
        int code = owner->GetStatus();
        Fesl::AchievementManagerImpl *errors = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            errors->TranslateError(code));
    }
}
