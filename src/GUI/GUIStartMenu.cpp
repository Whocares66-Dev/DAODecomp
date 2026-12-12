#include "PCH/GUIPCH.h"
#include "GUI/GUIStartMenu.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "Game/ScriptConstants.h"
#include "SmartData/TokenManager.h"

namespace GUI
{
Messages::ClassInfo GUIStartMenu::s_classInfo = {-1, 0};

// FUNCTION: 0x0072E6C0
void GUIStartMenu::Close()
{
    GUIScene::Close();
    g_clientExoApp->GetGUISystem()->UncacheScene(ScriptConst::GUI_START_MENU);
}

// FUNCTION: 0x0072E6E0
GUIStartMenu::~GUIStartMenu()
{
}

// FUNCTION: 0x0072E760 [thunk]:GUI::GUIStartMenu::`vector deleting destructor'

// FUNCTION: 0x0072E770 [thunk]:GUI::GUIStartMenu::`vector deleting destructor'

// FUNCTION: 0x0072E780 [thunk]:GUI::GUIStartMenu::`vector deleting destructor'

// FUNCTION: 0x0072E790
Messages::ClassInfo *GUIStartMenu::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072E7C0
void GUIStartMenu::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && GUIScene::StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0072E800
GUIStartMenu::GUIStartMenu(const GUIStartMenu &other) : GUIScene(other), data(other.data)
{
}

// FUNCTION: 0x0072E880
SmartData::SmartObject *GUIStartMenu::Clone()
{
    return new GUIStartMenu(*this);
}

// FUNCTION: 0x0072E8F0 GUI::GUIStartMenu::`scalar deleting destructor'

// FUNCTION: 0x0072E910
GUIStartMenu::GUIStartMenu() : GUIScene(L"StartMenu", L"startmenu2", 3, 0, 0), data()
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIStartMenu", this);
}

} // namespace GUI
