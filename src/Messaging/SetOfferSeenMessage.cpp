#include "SetOfferSeenMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetOfferSeenMessage::s_classInfo = {-1, 0};
unsigned int SetOfferSeenMessage::GetType::s_guard;

// From src/Messaging/0x004B27A0_SetOfferSeenMessage_GetType.cpp
// FUNCTION: 0x004B27A0
void *SetOfferSeenMessage::GetType()
{
    if ((SetOfferSeenMessage::GetType::s_guard & 1) == 0)
    {
        SetOfferSeenMessage::GetType::s_guard = SetOfferSeenMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004B27D0_SetOfferSeenMessage_InitType.cpp
// FUNCTION: 0x004B27D0
void SetOfferSeenMessage::InitType()
{
    if ((SetOfferSeenMessage::GetType::s_guard & 1) == 0)
    {
        SetOfferSeenMessage::GetType::s_guard = SetOfferSeenMessage::GetType::s_guard | 1;
        SetOfferSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x004B3950_SetOfferSeenMessage_Clone.cpp
// FUNCTION: 0x004B3950
void *SetOfferSeenMessage::Clone()
{
    return new SetOfferSeenMessage(*this);
}

// From src/Messaging/0x004B39C0_SetOfferSeenMessage_GetName.cpp
// FUNCTION: 0x004B39C0
void *SetOfferSeenMessage::GetName()
{
    static ECBase::ECString s_name(L"SetOfferSeenMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void SetOfferSeenMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&offerIndex);
}
