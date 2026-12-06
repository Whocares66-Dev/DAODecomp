#include "PCH/GUIPCH.h"
#include "GUI/GUIMain.h"
#include "SmartData/TokenManager.h"

template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);

namespace GUI
{
Messages::ClassInfo GUIMain::s_classInfo = {-1, 0};
const float GUIMain::s_defaultMinimapDistance = 36.0f;

// FUNCTION: 0x00733150
GUIMain::~GUIMain()
{
}

// FUNCTION: 0x00733200 GUI::GUIMain::GetClassInfo

// FUNCTION: 0x00733230 GUI::GUIMain::RegisterClass

// FUNCTION: 0x00733270
SmartData::SmartObject *GUIMain::Clone()
{
    return new GUIMain(*this);
}

// FUNCTION: 0x00733320
GUIMain::GUIMain() : GUIScene(L"Main", L"MainUI", 1, 0, 0), GUIMain_data(s_defaultMinimapDistance)
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIMain", this);
    AddNamedMember(L"MinimapDistance", &GUIMain_data);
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
