#include "GUI/GUISystem.h"
#include "GUI/ScaleformManager.h"
#include "SmartData/TokenManager.h"

// FUNCTION: 0x005239F0
void GUI::GUISystem::Shutdown()
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int hash = tm->tokens.GetMemberId(&s_name);
    tm->ClearObject(hash);
    ScaleformManager* m = scaleformManager;
    if (m != 0) {
        delete m;
    }
    scaleformManager = 0;
    GUIManager::Get()->DestroyInstance();
}
