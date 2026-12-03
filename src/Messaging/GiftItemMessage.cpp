#include "GiftItemMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GiftItemMessage::s_classInfo = {-1, 0};
unsigned int GiftItemMessage::GetType::s_guard;

// From src/Messaging/0x007726C0_GiftItemMessage_GetType.cpp
// FUNCTION: 0x007726C0
void *GiftItemMessage::GetType()
{
    if ((GiftItemMessage::GetType::s_guard & 1) == 0)
    {
        GiftItemMessage::GetType::s_guard = GiftItemMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00772700_GiftItemMessage_InitType.cpp
// FUNCTION: 0x00772700
void GiftItemMessage::InitType()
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

// FUNCTION: 0x007738C0
void GiftItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&field4);
    input->ReadUInt32(&field8);
}

// From src/Messaging/0x00776070_GiftItemMessage_Create.cpp
// FUNCTION: 0x00776070
void *GiftItemMessage::Create()
{
    return new GiftItemMessage();
}

// From src/Messaging/0x0077B300_GiftItemMessage_Clone.cpp
// FUNCTION: 0x0077B300
void *GiftItemMessage::Clone()
{
    return new GiftItemMessage(*this);
}

// From src/Messaging/0x0077B370_GiftItemMessage_GetName.cpp
// FUNCTION: 0x0077B370
void *GiftItemMessage::GetName()
{
    static ECBase::ECString s_name(L"GiftItemMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GiftItemMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GiftItemMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GiftItemMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void GiftItemMessage::vf20(int,int,int,int)
{}
