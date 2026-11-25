#include "CCArea.h"
#include "CCPlayer.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "EC/WorldTimer.h"

// FUNCTION: 0x0067F1C0
void CCArea::RaiseAreaLoadSpecialEvent(void* player, bool saved)
{
    int day;
    unsigned int ms;
    if (player != 0) {
        CCPlayer* pl = (CCPlayer*)player;
        EC::WorldTimer* timer = g_clientExoApp->worldTimer;
        timer->WorldTime(&day, &ms);
        CScriptEvent* event = new CScriptEvent();
        CCCreature* creature = pl->GetControlledCreature();
        event->type = (saved != false) + 0x28;
        if (creature != 0) {
            event->creator = creature->CGameObject_data.Get();
        }
        HandleEvent(10, pl->playerId, (void**)event, day, ms);
    }
}
