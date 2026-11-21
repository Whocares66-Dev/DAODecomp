#include "../../include/DisplayLastFullScreenGUIMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C331C8;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00772D50_DisplayLastFullScreenGUIMessage_GetType.cpp
// FUNCTION: 0x00772D50
void* DisplayLastFullScreenGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772D90_DisplayLastFullScreenGUIMessage_InitType.cpp
// FUNCTION: 0x00772D90
void * DisplayLastFullScreenGUIMessage::InitType()
{
    if ((DAT_00C331C8 & 1) == 0) {
        DAT_00C331C8 = DAT_00C331C8 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00777740_DisplayLastFullScreenGUIMessage_Create.cpp
// FUNCTION: 0x00777740
void * DisplayLastFullScreenGUIMessage::Create()
{
    return new DisplayLastFullScreenGUIMessage();
}

// From src/Messaging/0x0077BAE0_DisplayLastFullScreenGUIMessage_Clone.cpp
// FUNCTION: 0x0077BAE0
void * DisplayLastFullScreenGUIMessage::Clone()
{
    return new DisplayLastFullScreenGUIMessage(*this);
}

// From src/Messaging/0x0077BB50_DisplayLastFullScreenGUIMessage_GetName.cpp
// FUNCTION: 0x0077BB50
void * DisplayLastFullScreenGUIMessage::GetName()
{
    static std::wstring s_name(L"DisplayLastFullScreenGUIMessage");
    return &s_name;
}
