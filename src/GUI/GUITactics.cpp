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

// FUNCTION: 0x0072DB40
Messages::ClassInfo *GUI::GUITactics::GetClassInfo()
{
    return StaticClassInfo();
}

// The inherited return type is int. This override leaves EAX unspecified when
// already registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x0072DB90
int GUI::GUITactics::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            return SmartData::SmartObject::RegisterClass();
    }
} // HACK(0x0072DB90): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

// FUNCTION: 0x0072DBD0
SmartData::SmartObject *GUI::GUITactics::Clone()
{
    return new GUITactics(*this);
}
