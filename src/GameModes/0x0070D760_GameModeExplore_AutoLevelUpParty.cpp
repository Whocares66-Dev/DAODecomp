#include "GameModeExplore.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "AutoLevelUpMessage.h"
#include "SmartData/TokenManager.h"

extern CClientExoApp* g_clientExoApp;
namespace Messages { bool Send(Message* message, MessageReceiver* receiver); }

inline AutoLevelUpMessage::AutoLevelUpMessage(int id) : value(id) {}

static __forceinline SmartData::SmartObject* FindTokenObject(const ECBase::ECString& name)
{
    SmartData::TokenManager* manager = SmartData::TokenManager::Get();
    return manager->GetObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString*>(&name)));
}

// FUNCTION: 0x0070D760
void GameModeExplore::AutoLevelUpParty()
{
    CCParty* party = g_clientExoApp->GetParty();
    if (!party)
        return;
    int count = party->GetActiveCount();
    for (int i = 0; i < count; ++i) {
        unsigned int id = party->activePartyIds[i];
        CCCreature* creature = g_clientExoApp->GetCreatureById(id);
        if (creature && creature->canLevelUp.Get() &&
            creature->stats.Get() && creature->stats.Get()->GetAutoLevelUp()) {
            AutoLevelUpMessage message(id);
            Messages::Send(&message, FindTokenObject("GUILevelUp"));
        }
    }
}
