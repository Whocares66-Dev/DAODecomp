#include "../../include/ConsumeTutorialMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C35034;

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00772FB0_ConsumeTutorialMessage_GetType.cpp
// FUNCTION: 0x00772FB0
void* ConsumeTutorialMessage::GetType()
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

// From src/Messaging/0x00772FF0_ConsumeTutorialMessage_InitType.cpp
// FUNCTION: 0x00772FF0
void* ConsumeTutorialMessage::InitType()
{
    if ((DAT_00C35034 & 1) == 0) {
        DAT_00C35034 = DAT_00C35034 | 1;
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

// From src/Messaging/0x007779A0_ConsumeTutorialMessage_Create.cpp
// FUNCTION: 0x007779A0
void* ConsumeTutorialMessage::Create()
{
    return new ConsumeTutorialMessage();
}

// From src/Messaging/0x0077BD80_ConsumeTutorialMessage_Clone.cpp
// FUNCTION: 0x0077BD80
void* ConsumeTutorialMessage::Clone()
{
    return new ConsumeTutorialMessage(*this);
}

// From src/Messaging/0x0077BDF0_ConsumeTutorialMessage_GetName.cpp
// FUNCTION: 0x0077BDF0
void* ConsumeTutorialMessage::GetName()
{
    static std::wstring s_name(L"ConsumeTutorialMessage");
    return &s_name;
}
