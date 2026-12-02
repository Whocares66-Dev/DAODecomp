#include "ValidateActionMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ValidateActionMessage::s_classInfo = {-1, 0};
unsigned int ValidateActionMessage::GetType::s_guard;

void FUN_00AD8660();

// From src/Messaging/0x007AC340_ValidateActionMessage_GetType.cpp
// FUNCTION: 0x007AC340
void *ValidateActionMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC380_ValidateActionMessage_InitType.cpp
// FUNCTION: 0x007AC380
void ValidateActionMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007AC6E0_ValidateActionMessage_Create.cpp
// FUNCTION: 0x007AC6E0
void *ValidateActionMessage::Create()
{
    return new ValidateActionMessage();
}

// From src/Messaging/0x007ACBC0_ValidateActionMessage_Clone.cpp
// FUNCTION: 0x007ACBC0
void *ValidateActionMessage::Clone()
{
    return new ValidateActionMessage(*this);
}

// From src/Messaging/0x007ACC30_ValidateActionMessage_GetName.cpp
// FUNCTION: 0x007ACC30
void *ValidateActionMessage::GetName()
{
    static ECBase::ECString s_name(L"ValidateActionMessage");
    return &s_name;
}
