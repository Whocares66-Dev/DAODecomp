#include "SmartData/Attribute.h"
#include "HideFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)
#include "CCParty.h"
#include "GameMode.h"


namespace Messages {

bool Send(void* param_1, void* param_2);
}



class GUISystem {
public:
    char pad0[0x15c];
    SmartData::Attribute<unsigned int> attr;
};





class GameModeController {
public:
    char pad0[0x58];
    GameMode** modes;
    char pad1[0x74 - 0x5c];
    GameMode* currentModeObject;
    char pad2[0x8c - 0x78];
    unsigned int mode;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x158 - 0x118];
    GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GameModeGUI {
public:
    bool HandleMessage_PerformAbilityMessage(void* message);
};

// FUNCTION: 0x00718110
bool GameModeGUI::HandleMessage_PerformAbilityMessage(void* message)
{
    unsigned int mode = g_clientExoApp->gameModeController->mode;
    GameMode* cur = g_clientExoApp->gameModeController->currentModeObject;
    if (cur != 0) {
        GameModeController* gmc = g_clientExoApp->gameModeController;
        GameMode* target = gmc->modes[mode];
        Messages::Send(message, target);
        GameModeController* gmc2 = g_clientExoApp->gameModeController;
        GameMode* m = gmc2->modes[mode];
        if (m->IsInTargetingMode() == (void*)1) {
            CClientExoApp* app = g_clientExoApp;
            GUISystem* gui = app->guiSystem;
            if (gui != 0) {
                app->GetParty()->Select(gui->attr.Get(), false);
            }
            HideFullScreenGUIMessage msg;
            GameModeController* gmc3 = g_clientExoApp->gameModeController;
            Messages::Send(&msg, gmc3);
        }
    }
    return true;
}
