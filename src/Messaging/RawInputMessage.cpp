#include "RawInputMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RawInputMessage::s_classInfo = {-1, 0};
unsigned int RawInputMessage::GetType::s_guard;

void *operator new(unsigned int size);

// From src/Messaging/0x00775BB0_RawInputMessage_GetType.cpp
// FUNCTION: 0x00775BB0
void *RawInputMessage::GetType()
{
    if ((RawInputMessage::GetType::s_guard & 1) == 0)
    {
        RawInputMessage::GetType::s_guard = RawInputMessage::GetType::s_guard | 1;
        {
            if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
            {
                Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
                Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
            }
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00775BF0_RawInputMessage_InitType.cpp
// FUNCTION: 0x00775BF0
void RawInputMessage::InitType()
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
    if ((int)s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00779620_RawInputMessage_Create.cpp
// FUNCTION: 0x00779620
void *RawInputMessage::Create()
{
    return new RawInputMessage();
}

// From src/Messaging/0x0077FBE0_RawInputMessage_Clone.cpp
// FUNCTION: 0x0077FBE0
void *RawInputMessage::Clone()
{
    return new RawInputMessage(*this);
}

// From src/Messaging/0x0077FC50_RawInputMessage_GetName.cpp
// FUNCTION: 0x0077FC50
void *RawInputMessage::GetName()
{
    static ECBase::ECString s_name(L"RawInputMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RawInputMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RawInputMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RawInputMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RawInputMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void RawInputMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&inputWord);
}
