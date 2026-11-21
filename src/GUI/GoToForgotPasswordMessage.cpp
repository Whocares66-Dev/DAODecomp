#include "../../include/GUI/GoToForgotPasswordMessage.h"

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x00607900_GUI_GoToForgotPasswordMessage_CreateDefault.cpp
// FUNCTION: 0x00607900
void* __cdecl GUI::GoToForgotPasswordMessage::CreateDefault(void)
{
    return new GoToForgotPasswordMessage();
}

// From src/GUI/0x00609BE0_GUI_GoToForgotPasswordMessage_GetType.cpp
// FUNCTION: 0x00609BE0
void* GUI::GoToForgotPasswordMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609C10_GUI_GoToForgotPasswordMessage_Clone.cpp
// FUNCTION: 0x00609C10
void* GUI::GoToForgotPasswordMessage::Clone()
{
    return new GoToForgotPasswordMessage(*this);
}

// From src/GUI/0x00609C80_GUI_GoToForgotPasswordMessage_InitType.cpp
// FUNCTION: 0x00609C80
void GUI::GoToForgotPasswordMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609CA0_GUI_GoToForgotPasswordMessage_GetName.cpp
// FUNCTION: 0x00609CA0
void* GUI::GoToForgotPasswordMessage::GetName()
{
    static std::wstring s_name(L"GoToForgotPasswordMessage");
    return &s_name;
}
