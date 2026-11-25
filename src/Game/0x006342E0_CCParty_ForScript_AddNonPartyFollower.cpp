#include "CCParty.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "LodManager.h"

extern CClientExoApp* g_clientExoApp;
extern LodManager g_lodManager;

// FUNCTION: 0x006342E0
int CCParty::ForScript_AddNonPartyFollower(unsigned int id)
{
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature == 0) {
        return 0;
    }
    if (!nonPartyFollowerIds.VectorContains(id)) {
        if (!poolMembers.GetValueAddress()->VectorContains(id)) {
            nonPartyFollowerIds.push_back(id);
            creature->UpdateAILevel();
            creature->lodClass = 0;
            if (!static_cast<unsigned char>(creature->IsActive())) {
                creature->SetActive(1);
            }
            g_lodManager.bandPassTimer = -1.0f;
            vf64();
            return 1;
        }
    }
    return 0;
}
