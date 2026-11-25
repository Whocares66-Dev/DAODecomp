// Candidate for 0x0070C9A0 GameModeExplore::HandleMessage_MoveCharacterToLocationMessage.

#define DAOH_STATIC_s_movePressed bool
#include <GameModeExplore.h>
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "CCCreature.h"
#include "CCModule.h"

class CScriptEvent;

class TutorialControl {
public:
    void SendEvent(int type, CScriptEvent* ev);  // 0x00693290
};

void* GetControlledCreature();

// FUNCTION: 0x0070C9A0
bool GameModeExplore::HandleMessage_MoveCharacterToLocationMessage(void* message)
{
    if (!s_movePressed) {
        g_clientExoApp->guiSystem->PlayGUISound(3, L"Click");
        return true;
    }
    s_movePressed = false;
    CCCreature* creature = (CCCreature*)GetControlledCreature();
    if (creature == 0)
        return false;
    int r = ((int (__thiscall *)(CCCreature*))(*(void***)creature)[0x1d0 / 4])(creature);
    if (r == 0 && groundWalkable) {
        if (cursorHit != 0) {
            MoveTo(creature->CGameObject_data.Get(), (const Vector4f*)cursorHit, -1);
            if (g_clientExoApp->GetModule() != 0) {
                if (g_clientExoApp->GetModule()->field_0x498 != 0) {
                    CCModule* m = g_clientExoApp->GetModule();
                    m->field_0x498->SendEvent(0x431, 0);
                }
            }
        }
    }
    return true;
}
