#include "ExitPartyPickerMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ExitPartyPickerMessage::s_classInfo = {-1, 0};
unsigned int ExitPartyPickerMessage::GetType::s_guard;

// From src/Messaging/0x007654F0_ExitPartyPickerMessage_GetType.cpp
// FUNCTION: 0x007654F0
void *ExitPartyPickerMessage::GetType()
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

// From src/Messaging/0x00765530_ExitPartyPickerMessage_InitType.cpp
// FUNCTION: 0x00765530
void ExitPartyPickerMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00765A30_ExitPartyPickerMessage_Clone.cpp
// FUNCTION: 0x00765A30
void *ExitPartyPickerMessage::Clone()
{
    return new ExitPartyPickerMessage(*this);
}

// From src/Messaging/0x00765AA0_ExitPartyPickerMessage_GetName.cpp
// FUNCTION: 0x00765AA0
void *ExitPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ExitPartyPickerMessage");
    return &s_name;
}

// From src/Messaging/0x007797D0_ExitPartyPickerMessage_Create.cpp
// FUNCTION: 0x007797D0
void *ExitPartyPickerMessage::Create()
{
    return new ExitPartyPickerMessage();
}
