#include "ReConnectMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ReConnectMessage::s_classInfo = {-1, 0};
unsigned int ReConnectMessage::GetType::s_guard;

int __cdecl atexit(void(__cdecl *func)(void));

// From src/Messaging/0x004744B0_ReConnectMessage_GetType.cpp
// FUNCTION: 0x004744B0
void *ReConnectMessage::GetType()
{
    if ((ReConnectMessage::GetType::s_guard & 1) == 0)
    {
        ReConnectMessage::GetType::s_guard = ReConnectMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004744E0_ReConnectMessage_InitType.cpp
// FUNCTION: 0x004744E0
void ReConnectMessage::InitType()
{
    if ((ReConnectMessage::GetType::s_guard & 1) == 0)
    {
        ReConnectMessage::GetType::s_guard = ReConnectMessage::GetType::s_guard | 1;
        ReConnectMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00475040_ReConnectMessage_Create.cpp
// FUNCTION: 0x00475040
void *__cdecl ReConnectMessage::Create()
{
    return new ReConnectMessage();
}

// From src/Messaging/0x00475980_ReConnectMessage_Clone.cpp
// FUNCTION: 0x00475980
void *ReConnectMessage::Clone()
{
    return new ReConnectMessage(*this);
}

// From src/Messaging/0x004759F0_ReConnectMessage_GetName.cpp
// FUNCTION: 0x004759F0
void *ReConnectMessage::GetName()
{
    static ECBase::ECString s_name(L"ReConnectMessage");
    return &s_name;
}
