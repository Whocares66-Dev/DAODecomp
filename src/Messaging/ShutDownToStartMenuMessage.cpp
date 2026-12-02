#include "ShutDownToStartMenuMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShutDownToStartMenuMessage::s_classInfo = {-1, 0};
unsigned int ShutDownToStartMenuMessage::GetType::s_guard;

// From src/Messaging/0x00778FC0_ShutDownToStartMenuMessage_Create.cpp
// FUNCTION: 0x00778FC0
void *ShutDownToStartMenuMessage::Create()
{
    return new ShutDownToStartMenuMessage();
}

// From src/Messaging/0x0077F140_ShutDownToStartMenuMessage_Clone.cpp
// FUNCTION: 0x0077F140
void *ShutDownToStartMenuMessage::Clone()
{
    return new ShutDownToStartMenuMessage(*this);
}

// From src/Messaging/0x0077F1B0_ShutDownToStartMenuMessage_GetName.cpp
// FUNCTION: 0x0077F1B0
void *ShutDownToStartMenuMessage::GetName()
{
    static ECBase::ECString s_name(L"ShutDownToStartMenuMessage");
    return &s_name;
}
