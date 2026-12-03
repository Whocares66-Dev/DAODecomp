#include "GUI/GUIConversation.h"
#include "GUI/GUISystem.h"
Messages::ClassInfo GUI::GUIConversation::s_classInfo = {-1, 0};

// FUNCTION: 0x007336E0
GUI::GUIConversation::GUIConversation() : GUIScene(L"Conversation", L"conversation", 5, 0, 0)
{
}

// FUNCTION: 0x007337A0
GUI::GUIConversation::~GUIConversation()
{
}

// FUNCTION: 0x007337F0
Messages::ClassInfo *GUI::GUIConversation::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733840
void GUI::GUIConversation::OnShow()
{
    GUISystem *guiSystem = system;
    guiSystem->CloseScreen(*filename.GetValueAddress());
    GUIScene::OnShow();
}

// The inherited return type is int. This override leaves EAX unspecified when
// already registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)
// FUNCTION: 0x00733870
int GUI::GUIConversation::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            return SmartData::SmartObject::RegisterClass();
    }
} // HACK(0x00733870): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

// FUNCTION: 0x007338B0
SmartData::SmartObject *GUI::GUIConversation::Clone()
{
    return new GUIConversation(*this);
}
