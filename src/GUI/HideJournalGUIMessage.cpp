#include "GUI/HideJournalGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::HideJournalGUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::HideJournalGUIMessage::GetType::s_guard;

// From src/GUI/0x006070E0_GUI_HideJournalGUIMessage_Create.cpp
// FUNCTION: 0x006070E0
Messages::Message *GUI::HideJournalGUIMessage::Create()
{
    return new HideJournalGUIMessage();
}

// From src/GUI/0x00608700_GUI_HideJournalGUIMessage_GetType.cpp
// FUNCTION: 0x00608700
inline __declspec(noinline) void *GUI::HideJournalGUIMessage::GetType()
{
    if ((GUI::HideJournalGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideJournalGUIMessage::GetType::s_guard = GUI::HideJournalGUIMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608730_GUI_HideJournalGUIMessage_Clone.cpp
// FUNCTION: 0x00608730
void *GUI::HideJournalGUIMessage::Clone()
{
    return new HideJournalGUIMessage(*this);
}

// From src/GUI/0x006087A0_GUI_HideJournalGUIMessage_InitType.cpp
// FUNCTION: 0x006087A0
void GUI::HideJournalGUIMessage::InitType()
{
    if ((GUI::HideJournalGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::HideJournalGUIMessage::GetType::s_guard = GUI::HideJournalGUIMessage::GetType::s_guard | 1;
        GUI::HideJournalGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x006087C0_GUI_HideJournalGUIMessage_GetName.cpp
// FUNCTION: 0x006087C0
void *GUI::HideJournalGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"HideJournalGUIMessage");
    return &s_name;
}
