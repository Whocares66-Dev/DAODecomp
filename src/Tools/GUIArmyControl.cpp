#include "PCH/GamePCH.h"
#include "GUI/GUIArmyControl.h"
#include "NoWinClassMacros.h"

Messages::ClassInfo GUI::GUIArmyControl::s_classInfo = {-1, 0};

// FUNCTION: 0x0072B1C0
GUI::GUIArmyControl::GUIArmyControl() : GUIScene(L"ArmyControl", L"ArmyControl", 1, 0, 0)
{
}

// FUNCTION: 0x0072B280
GUI::GUIArmyControl::~GUIArmyControl()
{
}

// FUNCTION: 0x0072B2A0
void GUI::GUIArmyControl::OnShow()
{
    GUIScene::OnShow();
}

// FUNCTION: 0x0072B2B0 [thunk]:GUI::GUIArmyControl::`vector deleting destructor'
// FUNCTION: 0x0072B2C0 [thunk]:GUI::GUIArmyControl::`vector deleting destructor'
// FUNCTION: 0x0072B2D0 [thunk]:GUI::GUIArmyControl::`vector deleting destructor'

// FUNCTION: 0x0072B2E0
Messages::ClassInfo *GUI::GUIArmyControl::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072B310 GUI::GUIArmyControl::`scalar deleting destructor'

// FUNCTION: 0x0072B330
void GUI::GUIArmyControl::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072B370
SmartData::SmartObject *GUI::GUIArmyControl::Clone()
{
    return new GUIArmyControl(*this);
}
