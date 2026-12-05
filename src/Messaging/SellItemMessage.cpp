#include "PCH/GUIPCH.h"
#include "SellItemMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo SellItemMessage::s_classInfo = {-1, 0};
unsigned int SellItemMessage::GetType::s_guard;

// From src/Messaging/0x007EB200_SellItemMessage_GetType.cpp
// FUNCTION: 0x007EB200
void *SellItemMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007EB230_SellItemMessage_Clone.cpp
// FUNCTION: 0x007EB230
void *SellItemMessage::Clone()
{
    return new SellItemMessage(*this);
}

// From src/Messaging/0x007EB2B0_SellItemMessage_InitType.cpp
// FUNCTION: 0x007EB2B0
void SellItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007EB2D0_SellItemMessage_GetName.cpp
// FUNCTION: 0x007EB2D0
void *SellItemMessage::GetName()
{
    static ECBase::ECString s_name(L"SellItemMessage");
    return &s_name;
}

// the exe folds this body with 0x00773BD0
void SellItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
    input->ReadInt32(&count);
}
