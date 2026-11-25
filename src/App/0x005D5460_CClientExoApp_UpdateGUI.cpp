// Candidate for 0x005D5460 CClientExoApp::UpdateGUI. Check: python tools/daocheck.py <this file>

#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
namespace GUI {

class GUIFloatyLayer {
public:
    void Update();
};
}

class FloatyLayer {
public:
    static void* Get();
};

class GameModeController {
public:
    char pad0[0x78];
    int currentMode;
};


// FUNCTION: 0x005D5460
void CClientExoApp::UpdateGUI(float delta, float time)
{
    guiSystem->Update(delta, time, 0);
    GameModeController* gmc = gameModeController;
    if (gmc != 0 && gmc->currentMode != 9) {
        GUI::GUIFloatyLayer* layer = (GUI::GUIFloatyLayer*)FloatyLayer::Get();
        layer->Update();
    }
}
