#include "GUI/GUIArmyControl.h"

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

// FUNCTION: 0x0072B2E0
Messages::ClassInfo *GUI::GUIArmyControl::GetClassInfo()
{
    return StaticClassInfo();
}

// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x0072B330
int GUI::GUIArmyControl::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
}
#pragma warning(pop)

// FUNCTION: 0x0072B370
SmartData::SmartObject *GUI::GUIArmyControl::Clone()
{
    return new GUIArmyControl(*this);
}
