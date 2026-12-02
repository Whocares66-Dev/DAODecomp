#include "ShowFloatyMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowFloatyMessage::s_classInfo = {-1, 0};
unsigned int ShowFloatyMessage::GetType::s_guard;

// From src/Messaging/0x00775050_ShowFloatyMessage_GetType.cpp
// FUNCTION: 0x00775050
void *ShowFloatyMessage::GetType()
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

// From src/Messaging/0x00775090_ShowFloatyMessage_InitType.cpp
// FUNCTION: 0x00775090
void ShowFloatyMessage::InitType()
{
    if ((ShowFloatyMessage::GetType::s_guard & 1) == 0)
    {
        ShowFloatyMessage::GetType::s_guard = ShowFloatyMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778C60_ShowFloatyMessage_Create.cpp
// FUNCTION: 0x00778C60
Messages::GameMessage *ShowFloatyMessage::Create()
{
    return new ShowFloatyMessage();
}

// From src/Messaging/0x0077EC00_ShowFloatyMessage_Clone.cpp
// FUNCTION: 0x0077EC00
void *ShowFloatyMessage::Clone()
{
    ShowFloatyMessage *p = new ShowFloatyMessage(*this);
    return p;
}

// From src/Messaging/0x0077EC70_ShowFloatyMessage_GetName.cpp
// FUNCTION: 0x0077EC70
void *ShowFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowFloatyMessage");
    return &s_name;
}
