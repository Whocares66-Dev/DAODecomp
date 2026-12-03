#include "GUI/GUIChanters.h"

// FUNCTION: 0x0072DC60
GUI::GUIChanters::GUIChanters() : GUIScene(L"Chanters", L"Chanters", 3, 0, 0)
{
}

// From src/GUI/0x0072DD20_GUI_GUIChanters_GUIChanters.cpp

// FUNCTION: 0x0072DD20
GUI::GUIChanters::~GUIChanters()
{
}

// FUNCTION: 0x0072DE00
SmartData::SmartObject *GUI::GUIChanters::Clone()
{
    return new GUIChanters(*this);
}

Messages::ClassInfo GUI::GUIChanters::s_classInfo = {-1, 0};

// From src/GUI/0x0072DD70_GUI_GUIChanters_GetClassInfo.cpp
// FUNCTION: 0x0072DD70
Messages::ClassInfo *GUI::GUIChanters::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x0072DDC0_GUI_GUIChanters_RegisterClass.cpp
// The executable leaves the return value unspecified when the class is already
// registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x0072DDC0
int GUI::GUIChanters::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            return SmartData::SmartObject::RegisterClass();
        }
    }
} // HACK(0x0072DDC0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)
