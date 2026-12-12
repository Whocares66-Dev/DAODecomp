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

// FUNCTION: 0x007337C0 [thunk]:GUI::GUIConversation::`vector deleting destructor'
// FUNCTION: 0x007337D0 [thunk]:GUI::GUIConversation::`vector deleting destructor'
// FUNCTION: 0x007337E0 [thunk]:GUI::GUIConversation::`vector deleting destructor'

// FUNCTION: 0x007337F0
Messages::ClassInfo *GUI::GUIConversation::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00733820 GUI::GUIConversation::`scalar deleting destructor'

// FUNCTION: 0x00733840
void GUI::GUIConversation::OnShow()
{
    GUISystem *guiSystem = system;
    guiSystem->CloseScreen(*filename.GetValueAddress());
    GUIScene::OnShow();
}

// FUNCTION: 0x00733870
void GUI::GUIConversation::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
            SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x007338B0
SmartData::SmartObject *GUI::GUIConversation::Clone()
{
    return new GUIConversation(*this);
}
