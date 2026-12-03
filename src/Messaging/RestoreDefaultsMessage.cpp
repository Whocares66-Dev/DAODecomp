#include "RestoreDefaultsMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RestoreDefaultsMessage::s_classInfo = {-1, 0};
unsigned int RestoreDefaultsMessage::GetType::s_guard;

// From src/Messaging/0x005DD710_RestoreDefaultsMessage_GetType.cpp
// FUNCTION: 0x005DD710
void *RestoreDefaultsMessage::GetType()
{
    if ((RestoreDefaultsMessage::GetType::s_guard & 1) == 0)
    {
        RestoreDefaultsMessage::GetType::s_guard = RestoreDefaultsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007758C0_RestoreDefaultsMessage_InitType.cpp
// FUNCTION: 0x007758C0
void RestoreDefaultsMessage::InitType()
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

// From src/Messaging/0x00779330_RestoreDefaultsMessage_Create.cpp
// FUNCTION: 0x00779330
void *RestoreDefaultsMessage::Create()
{
    return new RestoreDefaultsMessage();
}

// From src/Messaging/0x0077F780_RestoreDefaultsMessage_Clone.cpp
// FUNCTION: 0x0077F780
void *RestoreDefaultsMessage::Clone()
{
    return new RestoreDefaultsMessage(*this);
}

// From src/Messaging/0x0077F7F0_RestoreDefaultsMessage_GetName.cpp
// FUNCTION: 0x0077F7F0
void *RestoreDefaultsMessage::GetName()
{
    static ECBase::ECString s_name(L"RestoreDefaultsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RestoreDefaultsMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void RestoreDefaultsMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RestoreDefaultsMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RestoreDefaultsMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RestoreDefaultsMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void RestoreDefaultsMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&tabIndex);
}
