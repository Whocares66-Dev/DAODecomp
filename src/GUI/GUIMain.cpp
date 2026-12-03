#include "GUI/GUIMain.h"
#include "SmartData/TokenManager.h"

#pragma warning(disable : 4716) // RegisterClass has an int signature and no
                                // result on the fall-through path.

namespace GUI
{

Messages::ClassInfo GUIMain::s_classInfo = {-1, 0};

// FUNCTION: 0x00733150
GUIMain::~GUIMain()
{
}

// FUNCTION: 0x00733200
Messages::ClassInfo *GUIMain::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733230
int GUIMain::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
} // HACK(0x00733230): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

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
