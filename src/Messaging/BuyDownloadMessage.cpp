#include "BuyDownloadMessage.h"

Messages::ClassInfo BuyDownloadMessage::s_classInfo = {-1, 0};
unsigned int BuyDownloadMessage::GetType::s_guard;

// From src/Messaging/0x004B2590_BuyDownloadMessage_BuyDownloadMessage.cpp
// FUNCTION: 0x004B2590
BuyDownloadMessage::BuyDownloadMessage()
{
}

// From src/Messaging/0x004B25F0_BuyDownloadMessage_GetType.cpp
// FUNCTION: 0x004B25F0
void *BuyDownloadMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        BuyDownloadMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &BuyDownloadMessage::s_classInfo;
}

// From src/Messaging/0x004B2620_BuyDownloadMessage_InitType.cpp
// FUNCTION: 0x004B2620
void BuyDownloadMessage::InitType()
{
    if ((BuyDownloadMessage::GetType::s_guard & 1) == 0)
    {
        BuyDownloadMessage::GetType::s_guard = BuyDownloadMessage::GetType::s_guard | 1;
        BuyDownloadMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x004B2640_BuyDownloadMessage_BuyDownloadMessage_constBuyDownloadMessage.cpp
// FUNCTION: 0x004B2640
BuyDownloadMessage::BuyDownloadMessage(const BuyDownloadMessage &other) : Messages::Message(other), name(other.name)
{
}

// From src/Messaging/0x004B2F50_BuyDownloadMessage_Create.cpp
// FUNCTION: 0x004B2F50
void *BuyDownloadMessage::Create()
{
    return new BuyDownloadMessage();
}

// From src/Messaging/0x004B35D0_BuyDownloadMessage_Clone.cpp
// FUNCTION: 0x004B35D0
void *BuyDownloadMessage::Clone()
{
    return new BuyDownloadMessage(*this);
}

// From src/Messaging/0x004B3640_BuyDownloadMessage_GetName.cpp
// FUNCTION: 0x004B3640
void *BuyDownloadMessage::GetName()
{
    static ECBase::ECString s_name(L"BuyDownloadMessage");
    return &s_name;
}
