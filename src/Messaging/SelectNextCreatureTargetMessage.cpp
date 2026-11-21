#include "../../include/SelectNextCreatureTargetMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C360D8;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00772A80_SelectNextCreatureTargetMessage_GetType.cpp
// FUNCTION: 0x00772A80
void* SelectNextCreatureTargetMessage::GetType()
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

// From src/Messaging/0x00772AC0_SelectNextCreatureTargetMessage_InitType.cpp
// FUNCTION: 0x00772AC0
void* SelectNextCreatureTargetMessage::InitType()
{
    if ((DAT_00C360D8 & 1) == 0) {
        DAT_00C360D8 = DAT_00C360D8 | 1;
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

// From src/Messaging/0x00777520_SelectNextCreatureTargetMessage_Create.cpp
// FUNCTION: 0x00777520
Messages::Message * SelectNextCreatureTargetMessage::Create()
{
    return new SelectNextCreatureTargetMessage();
}

// From src/Messaging/0x0077B840_SelectNextCreatureTargetMessage_Clone.cpp
// FUNCTION: 0x0077B840
void * SelectNextCreatureTargetMessage::Clone()
{
    return new SelectNextCreatureTargetMessage(*this);
}

// From src/Messaging/0x0077B8B0_SelectNextCreatureTargetMessage_GetName.cpp
// FUNCTION: 0x0077B8B0
void * SelectNextCreatureTargetMessage::GetName()
{
    static std::wstring s_name(L"SelectNextCreatureTargetMessage");
    return &s_name;
}
