#include "PCH/GUIPCH.h"
#include "GUI/GUIChanters.h"

Messages::ClassInfo GUI::GUIChanters::s_classInfo = {-1, 0};

// FUNCTION: 0x0072DC60
GUI::GUIChanters::GUIChanters() : GUIScene(L"Chanters", L"Chanters", 3, 0, 0)
{
}

// FUNCTION: 0x0072DD20
GUI::GUIChanters::~GUIChanters()
{
}

// FUNCTION: 0x0072DD40 [thunk]:GUI::GUIChanters::`vector deleting destructor'

// FUNCTION: 0x0072DD50 [thunk]:GUI::GUIChanters::`vector deleting destructor'

// FUNCTION: 0x0072DD60 [thunk]:GUI::GUIChanters::`vector deleting destructor'

// FUNCTION: 0x0072DD70
Messages::ClassInfo *GUI::GUIChanters::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072DDA0 GUI::GUIChanters::`scalar deleting destructor'

// FUNCTION: 0x0072DDC0
void GUI::GUIChanters::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072DE00
SmartData::SmartObject *GUI::GUIChanters::Clone()
{
    return new GUIChanters(*this);
}
