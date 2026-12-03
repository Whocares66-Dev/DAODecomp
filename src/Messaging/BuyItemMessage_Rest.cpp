#include "BuyItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo BuyItemMessage::s_classInfo = {-1, 0};
unsigned int BuyItemMessage::GetType::s_guard;

// FUNCTION: 0x00773BD0
void BuyItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
    input->ReadInt32(&count);
}

// From src/Messaging/0x007EB0C0_BuyItemMessage_GetType.cpp
// FUNCTION: 0x007EB0C0
void *BuyItemMessage::GetType()
{
    if ((BuyItemMessage::GetType::s_guard & 1) == 0)
    {
        BuyItemMessage::GetType::s_guard = BuyItemMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007EB0F0_BuyItemMessage_Clone.cpp
// FUNCTION: 0x007EB0F0
void *BuyItemMessage::Clone()
{
    return new BuyItemMessage(*this);
}

// From src/Messaging/0x007EB170_BuyItemMessage_InitType.cpp
// FUNCTION: 0x007EB170
void BuyItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007EB190_BuyItemMessage_GetName.cpp
// FUNCTION: 0x007EB190
void *BuyItemMessage::GetName()
{
    static ECBase::ECString s_name(L"BuyItemMessage");
    return &s_name;
}
