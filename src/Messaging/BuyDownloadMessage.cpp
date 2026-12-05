#include "PCH/GUIPCH.h"
#include "BuyDownloadMessage.h"
#include "Messages/DataStream.h"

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
    if ((BuyDownloadMessage::GetType::s_guard & 1) == 0)
    {
        BuyDownloadMessage::GetType::s_guard = BuyDownloadMessage::GetType::s_guard | 1;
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

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void BuyDownloadMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}
