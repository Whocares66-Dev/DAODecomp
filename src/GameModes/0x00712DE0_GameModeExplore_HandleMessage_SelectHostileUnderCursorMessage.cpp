#include "GameModeExplore.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "MessageRegistry.h"
#include "PerformPrimaryActionOnTargetUnderCursorMessage.h"

// FUNCTION: 0x00712DE0
bool GameModeExplore::HandleMessage_SelectHostileUnderCursorMessage(void* message)
{
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        ECBase::ECDynArray<CCCreature*> targets(0);
        party->GetSelectionFiltered(0x80, &targets);
        ObjectId cursor = cursorObject;
        for (unsigned int i = 0; i < targets.size(); ++i) {
            CCCreature* creature = targets[i];
            int controlledId = (g_clientExoApp == 0) ? -1 : g_clientExoApp->GetControlledCreatureId();
            if (GetHostileTargetOfCreatureId(controlledId) != -1) {
                PerformPrimaryActionOnTargetUnderCursorMessage msg;
                Messages::Send(&msg, this);
            }
            if (creature != 0 && creature->combatData != 0) {
                creature->combatData->attackTargetId = cursor;
            }
        }
    }
    return true;
}
