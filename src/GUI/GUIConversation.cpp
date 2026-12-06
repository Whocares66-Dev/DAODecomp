#include "PCH/GUIPCH.h"
#include "GUI/GUIConversation.h"
#include "GUI/GUISystem.h"

template <>
ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                       SmartData::ObserverNotification>::GetValueAddress();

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
// FUNCTION: 0x00733870
void GUI::GUIConversation::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x007338B0
SmartData::SmartObject *GUI::GUIConversation::Clone()
{
    return new GUIConversation(*this);
}
