#include "RefreshCreditEntriesMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RefreshCreditEntriesMessage::s_classInfo = {-1, 0};
unsigned int RefreshCreditEntriesMessage::GetType::s_guard;

// From src/Messaging/0x0064CA70_RefreshCreditEntriesMessage_GetType.cpp
// FUNCTION: 0x0064CA70
void *RefreshCreditEntriesMessage::GetType()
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

// From src/Messaging/0x00774900_RefreshCreditEntriesMessage_InitType.cpp
// FUNCTION: 0x00774900
void RefreshCreditEntriesMessage::InitType()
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

// From src/Messaging/0x00778790_RefreshCreditEntriesMessage_Create.cpp
// FUNCTION: 0x00778790
Messages::Message *RefreshCreditEntriesMessage::Create()
{
    return new RefreshCreditEntriesMessage();
}

// From src/Messaging/0x0077E260_RefreshCreditEntriesMessage_Clone.cpp
// FUNCTION: 0x0077E260
void *RefreshCreditEntriesMessage::Clone()
{
    return new RefreshCreditEntriesMessage(*this);
}

// From src/Messaging/0x0077E2D0_RefreshCreditEntriesMessage_GetName.cpp
// FUNCTION: 0x0077E2D0
void *RefreshCreditEntriesMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshCreditEntriesMessage");
    return &s_name;
}
