#include "MakeDonationMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo MakeDonationMessage::s_classInfo = {-1, 0};
unsigned int MakeDonationMessage::GetType::s_guard;

// From src/Messaging/0x007744B0_MakeDonationMessage_GetType.cpp
// FUNCTION: 0x007744B0
void *MakeDonationMessage::GetType()
{
    if ((MakeDonationMessage::GetType::s_guard & 1) == 0)
    {
        MakeDonationMessage::GetType::s_guard = MakeDonationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007744F0_MakeDonationMessage_InitType.cpp
// FUNCTION: 0x007744F0
void MakeDonationMessage::InitType()
{
    if ((MakeDonationMessage::GetType::s_guard & 1) == 0)
    {
        MakeDonationMessage::GetType::s_guard = MakeDonationMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007769F0_MakeDonationMessage_Create.cpp
// FUNCTION: 0x007769F0
void *MakeDonationMessage::Create()
{
    return new MakeDonationMessage();
}

// From src/Messaging/0x0077DD20_MakeDonationMessage_Clone.cpp
// FUNCTION: 0x0077DD20
void *MakeDonationMessage::Clone()
{
    return new MakeDonationMessage(*this);
}

// From src/Messaging/0x0077DD90_MakeDonationMessage_GetName.cpp
// FUNCTION: 0x0077DD90
void *MakeDonationMessage::GetName()
{
    static ECBase::ECString s_name(L"MakeDonationMessage");
    return &s_name;
}
