#include "../../include/GUI/HideInventoryGUIMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x00607020_GUI_HideInventoryGUIMessage_Create.cpp
// FUNCTION: 0x00607020
Messages::Message* GUI::HideInventoryGUIMessage::Create()
{
    return new HideInventoryGUIMessage();
}

// From src/GUI/0x006084A0_GUI_HideInventoryGUIMessage_GetType.cpp
// FUNCTION: 0x006084A0
void* GUI::HideInventoryGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006084D0_GUI_HideInventoryGUIMessage_Clone.cpp
// FUNCTION: 0x006084D0
void* GUI::HideInventoryGUIMessage::Clone()
{
    return new HideInventoryGUIMessage(*this);
}

// From src/GUI/0x00608540_GUI_HideInventoryGUIMessage_InitType.cpp
// FUNCTION: 0x00608540
void GUI::HideInventoryGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608560_GUI_HideInventoryGUIMessage_GetName.cpp
// FUNCTION: 0x00608560
void* GUI::HideInventoryGUIMessage::GetName()
{
    static std::wstring s_name(L"HideInventoryGUIMessage");
    return &s_name;
}
