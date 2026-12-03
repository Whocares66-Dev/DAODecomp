#include "AcquireAllItemsMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AcquireAllItemsMessage::s_classInfo = {-1, 0};
unsigned int AcquireAllItemsMessage::GetType::s_guard;

// From src/Messaging/0x00773720_AcquireAllItemsMessage_GetType.cpp
// FUNCTION: 0x00773720
void *AcquireAllItemsMessage::GetType()
{
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0)
    {
        AcquireAllItemsMessage::GetType::s_guard = AcquireAllItemsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773760_AcquireAllItemsMessage_InitType.cpp
// FUNCTION: 0x00773760
void AcquireAllItemsMessage::InitType()
{
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0)
    {
        AcquireAllItemsMessage::GetType::s_guard = AcquireAllItemsMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007788F0_AcquireAllItemsMessage_Create.cpp
// FUNCTION: 0x007788F0
void *AcquireAllItemsMessage::Create()
{
    return new AcquireAllItemsMessage();
}

// From src/Messaging/0x0077C9D0_AcquireAllItemsMessage_Clone.cpp
// FUNCTION: 0x0077C9D0
void *AcquireAllItemsMessage::Clone()
{
    AcquireAllItemsMessage *p = new AcquireAllItemsMessage(*this);
    return p;
}

// From src/Messaging/0x0077CA40_AcquireAllItemsMessage_GetName.cpp
// FUNCTION: 0x0077CA40
void *AcquireAllItemsMessage::GetName()
{
    static ECBase::ECString s_name(L"AcquireAllItemsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AcquireAllItemsMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcquireAllItemsMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcquireAllItemsMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AcquireAllItemsMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AcquireAllItemsMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&sourceId);
}
