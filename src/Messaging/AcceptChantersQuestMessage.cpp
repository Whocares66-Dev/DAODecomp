#include "AcceptChantersQuestMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo AcceptChantersQuestMessage::s_classInfo = {-1, 0};
unsigned int AcceptChantersQuestMessage::GetType::s_guard;

// From src/Messaging/0x007742D0_AcceptChantersQuestMessage_GetType.cpp
// FUNCTION: 0x007742D0
void *AcceptChantersQuestMessage::GetType()
{
    if ((AcceptChantersQuestMessage::GetType::s_guard & 1) == 0)
    {
        AcceptChantersQuestMessage::GetType::s_guard = AcceptChantersQuestMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774310_AcceptChantersQuestMessage_InitType.cpp
// FUNCTION: 0x00774310
void AcceptChantersQuestMessage::InitType()
{
    if ((AcceptChantersQuestMessage::GetType::s_guard & 1) == 0)
    {
        AcceptChantersQuestMessage::GetType::s_guard = AcceptChantersQuestMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x007767D0_AcceptChantersQuestMessage_Create.cpp
// FUNCTION: 0x007767D0
void *AcceptChantersQuestMessage::Create()
{
    return new AcceptChantersQuestMessage();
}

// From src/Messaging/0x0077DA80_AcceptChantersQuestMessage_Clone.cpp
// FUNCTION: 0x0077DA80
void *AcceptChantersQuestMessage::Clone()
{
    return new AcceptChantersQuestMessage(*this);
}

// From src/Messaging/0x0077DAF0_AcceptChantersQuestMessage_GetName.cpp
// FUNCTION: 0x0077DAF0
void *AcceptChantersQuestMessage::GetName()
{
    static ECBase::ECString s_name(L"AcceptChantersQuestMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AcceptChantersQuestMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcceptChantersQuestMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AcceptChantersQuestMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AcceptChantersQuestMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AcceptChantersQuestMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&questIndex);
}
