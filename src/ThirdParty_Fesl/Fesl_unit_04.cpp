// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00421FB0.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/ListenerList.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/TxnPacket.h"
#include "ServiceHubImpl.h"
#include <EASTL/allocator.h>
#include <new>
#include <string.h>

__forceinline Fesl::AchievementGrant::AchievementGrant()
{
    key[0] = 0;
    name[0] = 0;
    count = 0;
}

int FUN_0041E7B0(int, int, const char *);

// Reads achievements and dispatches the completion callback.
// From src/ThirdParty_Fesl/0x0043B9A0_FUN_0043B9A0.cpp
// FUNCTION: 0x0043B9A0
void Fesl::AchievementManagerImpl::FUN_0043B9A0(Fesl::TxnPacket *input, int unused)
{
    if (!input->HasError())
    {
        Fesl::NextChunkReader it(input);
        Fesl::AchievementDefinitionRecord a;
        if (it.ReadNextDefinition(&a))
        {
            do
            {
                Fesl::AchievementGrant d;
                strncpy(d.key, a.group, 32);
                strncpy(d.name, a.name, 32);
                d.count = a.count;
                d.owner = a.owner;
                d.date = a.date;
                ownedGrants.values.push_back(d);
            } while (it.ReadNextDefinition(&a));
        }
        if (!ownedGrants.Count())
            FUN_0041E7B0(0x41434849, 0x45564e5a, 0);
        Fesl::AchievementManagerImpl *svc = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int result = svc->TranslateError(0);
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            result);
    }
    else
    {
        unsigned code = input->GetStatus();
        Fesl::AchievementManagerImpl *svc = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        int result = svc->TranslateError(code);
        callbacks.Notify1(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            result);
    }
}
