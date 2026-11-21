#include "../../include/GUI/ShowCharGenGUIMessage.h"

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x00607200_GUI_ShowCharGenGUIMessage_Create.cpp
// FUNCTION: 0x00607200
Messages::Message* GUI::ShowCharGenGUIMessage::Create()
{
    return new ShowCharGenGUIMessage();
}

// From src/GUI/0x00608A90_GUI_ShowCharGenGUIMessage_GetType.cpp
// FUNCTION: 0x00608A90
void* GUI::ShowCharGenGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608AC0_GUI_ShowCharGenGUIMessage_Clone.cpp
// FUNCTION: 0x00608AC0
void* GUI::ShowCharGenGUIMessage::Clone()
{
    return new ShowCharGenGUIMessage(*this);
}

// From src/GUI/0x00608B30_GUI_ShowCharGenGUIMessage_InitType.cpp
// FUNCTION: 0x00608B30
void GUI::ShowCharGenGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608B50_GUI_ShowCharGenGUIMessage_GetName.cpp
// FUNCTION: 0x00608B50
void* GUI::ShowCharGenGUIMessage::GetName()
{
    static unsigned int s_guard;
    static std::wstring s_name(L"ShowCharGenGUIMessage");
    return &s_name;
}
