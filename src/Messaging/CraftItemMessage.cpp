#include "CraftItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CraftItemMessage::s_classInfo = {-1, 0};
unsigned int CraftItemMessage::GetType::s_guard;

// From src/Messaging/0x00725B90_CraftItemMessage_Create.cpp
// FUNCTION: 0x00725B90
void *CraftItemMessage::Create()
{
    return new CraftItemMessage();
}

// From src/Messaging/0x00725D40_CraftItemMessage_GetType.cpp
// FUNCTION: 0x00725D40
void *CraftItemMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00725D70_CraftItemMessage_Clone.cpp
// FUNCTION: 0x00725D70
void *CraftItemMessage::Clone()
{
    return new CraftItemMessage(*this);
}

// From src/Messaging/0x00725DE0_CraftItemMessage_InitType.cpp
// FUNCTION: 0x00725DE0
void CraftItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00725E00_CraftItemMessage_GetName.cpp
// FUNCTION: 0x00725E00
void *CraftItemMessage::GetName()
{
    static ECBase::ECString s_name(L"CraftItemMessage");
    return &s_name;
}

// FUNCTION: 0x007735F0
void CraftItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&recipeId);
    input->ReadUInt32(&objectId);
}
