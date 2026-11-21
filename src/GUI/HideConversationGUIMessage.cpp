#include "../../include/GUI/HideConversationGUIMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x006071A0_GUI_HideConversationGUIMessage_Create.cpp
// FUNCTION: 0x006071A0
Messages::Message* GUI::HideConversationGUIMessage::Create()
{
    return new HideConversationGUIMessage();
}

// From src/GUI/0x00608960_GUI_HideConversationGUIMessage_GetType.cpp
// FUNCTION: 0x00608960
void* GUI::HideConversationGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608990_GUI_HideConversationGUIMessage_Clone.cpp
// FUNCTION: 0x00608990
void * GUI::HideConversationGUIMessage::Clone()
{
    return new GUI::HideConversationGUIMessage(*this);
}

// From src/GUI/0x00608A00_GUI_HideConversationGUIMessage_InitType.cpp
// FUNCTION: 0x00608A00
void GUI::HideConversationGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608A20_GUI_HideConversationGUIMessage_GetName.cpp
// FUNCTION: 0x00608A20
void * GUI::HideConversationGUIMessage::GetName()
{
    static std::wstring s_name(L"HideConversationGUIMessage");
    return &s_name;
}
