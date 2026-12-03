#include "BeginAccountCreationFlowMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo BeginAccountCreationFlowMessage::s_classInfo = {-1, 0};
unsigned int BeginAccountCreationFlowMessage::GetType::s_guard;

// From src/Messaging/0x006196E0_BeginAccountCreationFlowMessage_Create.cpp
// FUNCTION: 0x006196E0
void *__cdecl BeginAccountCreationFlowMessage::Create()
{
    return new BeginAccountCreationFlowMessage();
}

// From src/Messaging/0x00619EE0_BeginAccountCreationFlowMessage_GetType.cpp
// FUNCTION: 0x00619EE0
void *BeginAccountCreationFlowMessage::GetType()
{
    if ((BeginAccountCreationFlowMessage::GetType::s_guard & 1) == 0)
    {
        BeginAccountCreationFlowMessage::GetType::s_guard = BeginAccountCreationFlowMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00619F10_BeginAccountCreationFlowMessage_Clone.cpp
// FUNCTION: 0x00619F10
void *BeginAccountCreationFlowMessage::Clone()
{
    return new BeginAccountCreationFlowMessage(*this);
}

// From src/Messaging/0x00619F80_BeginAccountCreationFlowMessage_InitType.cpp
// FUNCTION: 0x00619F80
void BeginAccountCreationFlowMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00619FA0_BeginAccountCreationFlowMessage_GetName.cpp
// FUNCTION: 0x00619FA0
void *BeginAccountCreationFlowMessage::GetName()
{
    static ECBase::ECString s_name(L"BeginAccountCreationFlowMessage");
    return &s_name;
}
