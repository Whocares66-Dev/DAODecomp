#include "GameModeExplore.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "Input.h"
#include "GUI/PrintToConsoleMessage.h"

namespace Messages {
bool __cdecl Send(void* message, void* target);
}

CCCreature* __cdecl GetControlledCreature();
extern int g_selectedTarget;

// FUNCTION: 0x0070D030
void GameModeExplore::SelectTarget(int param_1)
{
    if (Input::Get()->IsDown(0x46) || Input::Get()->IsDown(0x3d)) {
        unk6EC = param_1;
    }
    if (param_1 != g_selectedTarget) {
        CCObject* obj = (param_1 != -1) ? g_clientExoApp->GetObjectById(param_1) : 0;
        g_selectedTarget = param_1;
        if (obj != 0) {
            Messages::Send(&GUI::PrintToConsoleMessage(obj->tagText + L" targeted", 9, 5.0f), g_clientExoApp->GetGUISystem());
        }
        CCCreature* creature = GetControlledCreature();
        if (creature != 0) {
            creature->SetLookAtTarget(g_selectedTarget, 2);
        }
        SetHoverObject(g_selectedTarget);
    }
}
