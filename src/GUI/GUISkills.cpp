#include "PCH/GUIPCH.h"
#include "GUI/GUISkills.h"
#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "SmartData/TokenManager.h"

namespace GUI
{
Messages::ClassInfo GUISkills::s_classInfo = {-1, 0};

// Folded with GUITactics::Close at 0x0072DB00.
void GUISkills::Close()
{
    GUIScene::Close();
}

// FUNCTION: 0x0072FB10
GUISkills::~GUISkills()
{
}

// FUNCTION: 0x0072FB30 [thunk]:GUI::GUISkills::`vector deleting destructor'

// FUNCTION: 0x0072FB40 [thunk]:GUI::GUISkills::`vector deleting destructor'

// FUNCTION: 0x0072FB50 [thunk]:GUI::GUISkills::`vector deleting destructor'

// FUNCTION: 0x0072FB60
Messages::ClassInfo *GUISkills::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072FB90 GUI::GUISkills::`scalar deleting destructor'

// FUNCTION: 0x0072FBB0
void GUISkills::OnShow()
{
    filename.Set("abilities");
    DragonAgeGUISystem *system = static_cast<DragonAgeGUISystem *>(g_clientExoApp->GetGUISystem());
    if (system != 0)
    {
        system->attr248.Set(3);
    }
    GUIScene::OnShow();
}

// FUNCTION: 0x0072FC50
void GUISkills::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072FC90
SmartData::SmartObject *GUISkills::Clone()
{
    return new GUISkills(*this);
}

// FUNCTION: 0x0072FD10
GUISkills::GUISkills() : GUIScene(L"Skills", L"skills", 3, 10, 4)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUISkills", this);
}

} // namespace GUI
