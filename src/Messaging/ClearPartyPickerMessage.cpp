#include "ClearPartyPickerMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ClearPartyPickerMessage::s_classInfo = {-1, 0};
unsigned int ClearPartyPickerMessage::GetType::s_guard;

// From src/Messaging/0x00765650_ClearPartyPickerMessage_GetType.cpp
// FUNCTION: 0x00765650
void *ClearPartyPickerMessage::GetType()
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

// From src/Messaging/0x00775EF0_ClearPartyPickerMessage_InitType.cpp
// FUNCTION: 0x00775EF0
void ClearPartyPickerMessage::InitType()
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

// From src/Messaging/0x007798B0_ClearPartyPickerMessage_Create.cpp
// FUNCTION: 0x007798B0
void *ClearPartyPickerMessage::Create()
{
    return new ClearPartyPickerMessage();
}

// From src/Messaging/0x0077FF60_ClearPartyPickerMessage_Clone.cpp
// FUNCTION: 0x0077FF60
void *ClearPartyPickerMessage::Clone()
{
    return new ClearPartyPickerMessage(*this);
}

// From src/Messaging/0x0077FFD0_ClearPartyPickerMessage_GetName.cpp
// FUNCTION: 0x0077FFD0
void *ClearPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearPartyPickerMessage");
    return &s_name;
}
