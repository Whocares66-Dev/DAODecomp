#include "PCH/GUIPCH.h"
#include "GUI/GUIMainMenu.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "GUI/GUISystem.h"
#include "TutorialControl.h"
#include "SmartData/TokenManager.h"

namespace GUI
{
Messages::ClassInfo GUIMainMenu::s_classInfo = {-1, 0};
} // namespace GUI

namespace GUI
{
static inline Messages::ClassInfo *SceneClassInfo()
{
    return static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
}
} // namespace GUI

namespace GUI
{
// FUNCTION: 0x0072DFD0
GUIMainMenu::GUIMainMenu() : GUIScene(L"MainMenu", L"MainMenu", 5, 0, 0x20)
{
}

// FUNCTION: 0x0072E090
GUIMainMenu::~GUIMainMenu()
{
}

// FUNCTION: 0x0072E0E0
Messages::ClassInfo *GUIMainMenu::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072E130
void GUIMainMenu::OnShow()
{
    if (g_clientExoApp->GetModule() != 0)
    {
        if (g_clientExoApp->GetModule()->tutorialControl != 0)
        {
            CCModule *module = g_clientExoApp->GetModule();
            module->tutorialControl->SetEnabled(false);
        }
    }
    system->HideHud();
    GUIScene::OnShow();
}

// FUNCTION: 0x0072E190
void GUIMainMenu::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && SceneClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0072E1D0
SmartData::SmartObject *GUIMainMenu::Clone()
{
    return new GUIMainMenu(*this);
}

} // namespace GUI
