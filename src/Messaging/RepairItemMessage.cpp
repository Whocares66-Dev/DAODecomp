#include "RepairItemMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RepairItemMessage::s_classInfo = {-1, 0};
unsigned int RepairItemMessage::GetType::s_guard;

// From src/Messaging/0x006061C0_RepairItemMessage_GetType.cpp
// FUNCTION: 0x006061C0
void *RepairItemMessage::GetType()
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

// From src/Messaging/0x00606200_RepairItemMessage_InitType.cpp
// FUNCTION: 0x00606200
void RepairItemMessage::InitType()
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

// From src/Messaging/0x00607BD0_RepairItemMessage_Create.cpp
// FUNCTION: 0x00607BD0
void *RepairItemMessage::Create()
{
    return new RepairItemMessage();
}

// From src/Messaging/0x0060AA00_RepairItemMessage_Clone.cpp
// FUNCTION: 0x0060AA00
void *RepairItemMessage::Clone()
{
    return new RepairItemMessage(*this);
}

// From src/Messaging/0x0060AA70_RepairItemMessage_GetName.cpp
// FUNCTION: 0x0060AA70
void *RepairItemMessage::GetName()
{
    static ECBase::ECString s_name(L"RepairItemMessage");
    return &s_name;
}
