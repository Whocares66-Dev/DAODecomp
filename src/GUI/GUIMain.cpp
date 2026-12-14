#include "PCH/GUIPCH.h"
#include "GUI/GUIMain.h"
#include "SmartData/TokenManager.h"

extern template SmartData::Attribute<float>::~Attribute();
extern template SmartData::Attribute<float>::Attribute(const SmartData::Attribute<float> &) throw();

namespace GUI
{
Messages::ClassInfo GUIMain::s_classInfo = {-1, 0};
const float GUIMain::s_defaultMinimapDistance = 36.0f;

// FUNCTION: 0x00733150
GUIMain::~GUIMain()
{
}

// FUNCTION: 0x007331D0 [thunk]:GUI::GUIMain::`vector deleting destructor'

// FUNCTION: 0x007331E0 [thunk]:GUI::GUIMain::`vector deleting destructor'

// FUNCTION: 0x007331F0 [thunk]:GUI::GUIMain::`vector deleting destructor'

// FUNCTION: 0x00733200 GUI::GUIMain::GetClassInfo

// FUNCTION: 0x00733230 GUI::GUIMain::RegisterClass

// FUNCTION: 0x00733270
SmartData::SmartObject *GUIMain::Clone()
{
    return new GUIMain(*this);
}

// FUNCTION: 0x00733300 GUI::GUIMain::`scalar deleting destructor'

// FUNCTION: 0x00733320
GUIMain::GUIMain() : GUIScene(L"Main", L"MainUI", 1, 0, 0), minimapDistance(s_defaultMinimapDistance)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIMain", this);
    AddNamedMember(L"MinimapDistance", &minimapDistance);
}

// the exe folds this body with GUI::GUIArmyControl::OnShow (0x0072B2A0)
void GUIMain::OnShow()
{
    GUIScene::OnShow();
}

// the exe folds this body with GUI::GUITactics::Close (0x0072DB00)
void GUIMain::Close()
{
    GUIScene::Close();
}

} // namespace GUI
