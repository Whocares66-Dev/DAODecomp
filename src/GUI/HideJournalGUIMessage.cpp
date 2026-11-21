#include "../../include/GUI/HideJournalGUIMessage.h"

extern unsigned int DAT_00c332a4;

extern ClassInfoNode DAT_00bf0c2c;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x006070E0_GUI_HideJournalGUIMessage_Create.cpp
// FUNCTION: 0x006070E0
Messages::Message* GUI::HideJournalGUIMessage::Create()
{
    return new HideJournalGUIMessage();
}

// From src/GUI/0x00608700_GUI_HideJournalGUIMessage_GetType.cpp
// FUNCTION: 0x00608700
void* GUI::HideJournalGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608730_GUI_HideJournalGUIMessage_Clone.cpp
// FUNCTION: 0x00608730
void* GUI::HideJournalGUIMessage::Clone()
{
    return new HideJournalGUIMessage(*this);
}

// From src/GUI/0x006087A0_GUI_HideJournalGUIMessage_InitType.cpp
// FUNCTION: 0x006087A0
void GUI::HideJournalGUIMessage::InitType()
{
    if ((DAT_00c332a4 & 1) == 0) {
        DAT_00c332a4 = DAT_00c332a4 | 1;
        GUI::HideJournalGUIMessage::s_classInfo.parent = &DAT_00bf0c2c;
    }
}

// From src/GUI/0x006087C0_GUI_HideJournalGUIMessage_GetName.cpp
// FUNCTION: 0x006087C0
void* GUI::HideJournalGUIMessage::GetName()
{
    static std::wstring s_name(L"HideJournalGUIMessage");
    return &s_name;
}
