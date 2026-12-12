#include "GUI/GUITactics.h"

Messages::ClassInfo GUI::GUITactics::s_classInfo = {-1, 0};

// FUNCTION: 0x0072DA00
GUI::GUITactics::GUITactics() : GUIScene(L"Tactics", L"Tactics", 3, 8, 0)
{
    showCount = 0;
}

// FUNCTION: 0x0072DAC0
GUI::GUITactics::~GUITactics()
{
}

// FUNCTION: 0x0072DAE0
void GUI::GUITactics::OnShow()
{
    GUIScene::OnShow();
    ++showCount;
}

// FUNCTION: 0x0072DB00
void GUI::GUITactics::Close()
{
    GUIScene::Close();
}

// FUNCTION: 0x0072DB10 [thunk]:GUI::GUITactics::`vector deleting destructor'
// FUNCTION: 0x0072DB20 [thunk]:GUI::GUITactics::`vector deleting destructor'
// FUNCTION: 0x0072DB30 [thunk]:GUI::GUITactics::`vector deleting destructor'

// FUNCTION: 0x0072DB40
Messages::ClassInfo *GUI::GUITactics::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072DB70 GUI::GUITactics::`scalar deleting destructor'

// FUNCTION: 0x0072DB90
void GUI::GUITactics::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
            SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0072DBD0
SmartData::SmartObject *GUI::GUITactics::Clone()
{
    return new GUITactics(*this);
}
