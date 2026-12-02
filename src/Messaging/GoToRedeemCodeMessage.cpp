#include "GoToRedeemCodeMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GoToRedeemCodeMessage::s_classInfo = {-1, 0};
unsigned int GoToRedeemCodeMessage::GetType::s_guard;

// From src/Messaging/0x00722CF0_GoToRedeemCodeMessage_Create.cpp
// FUNCTION: 0x00722CF0
void *GoToRedeemCodeMessage::Create()
{
    return new GoToRedeemCodeMessage();
}

// From src/Messaging/0x00722E00_GoToRedeemCodeMessage_GetType.cpp
// FUNCTION: 0x00722E00
void *GoToRedeemCodeMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00722E30_GoToRedeemCodeMessage_Clone.cpp
// FUNCTION: 0x00722E30
void *GoToRedeemCodeMessage::Clone()
{
    return new GoToRedeemCodeMessage(*this);
}

// From src/Messaging/0x00722EA0_GoToRedeemCodeMessage_InitType.cpp
// FUNCTION: 0x00722EA0
void GoToRedeemCodeMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00722EC0_GoToRedeemCodeMessage_GetName.cpp
// FUNCTION: 0x00722EC0
void *GoToRedeemCodeMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToRedeemCodeMessage");
    return &s_name;
}
