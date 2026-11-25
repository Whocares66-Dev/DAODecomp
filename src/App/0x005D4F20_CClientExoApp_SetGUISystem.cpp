#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "GUI/DragonAgeGUISystem.h"

extern CClientOptions* g_ClientOptions;

// FUNCTION: 0x005D4F20
void CClientExoApp::SetGUISystem(GUI::DragonAgeGUISystem* sys)
{
    guiSystem = sys;
    sys->Initialize(g_ClientOptions->attr118.GetValueAddress());
}