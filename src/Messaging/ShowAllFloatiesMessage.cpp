#include "ShowAllFloatiesMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowAllFloatiesMessage::s_classInfo = {-1, 0};
int ShowAllFloatiesMessage::GetType::s_guard;

// From src/Messaging/0x00775190_ShowAllFloatiesMessage_GetType.cpp
// FUNCTION: 0x00775190
void *ShowAllFloatiesMessage::GetType()
{
    if ((ShowAllFloatiesMessage::GetType::s_guard & 1) == 0)
    {
        ShowAllFloatiesMessage::GetType::s_guard = ShowAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007751D0_ShowAllFloatiesMessage_InitType.cpp
// FUNCTION: 0x007751D0
void ShowAllFloatiesMessage::InitType()
{
    if ((ShowAllFloatiesMessage::GetType::s_guard & 1) == 0)
    {
        ShowAllFloatiesMessage::GetType::s_guard = ShowAllFloatiesMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00778D40_ShowAllFloatiesMessage_Create.cpp
// FUNCTION: 0x00778D40
void *ShowAllFloatiesMessage::Create()
{
    return new ShowAllFloatiesMessage();
}

// From src/Messaging/0x0077EDC0_ShowAllFloatiesMessage_Clone.cpp
// FUNCTION: 0x0077EDC0
void *ShowAllFloatiesMessage::Clone()
{
    return new ShowAllFloatiesMessage(*this);
}

// From src/Messaging/0x0077EE30_ShowAllFloatiesMessage_GetName.cpp
// FUNCTION: 0x0077EE30
void *ShowAllFloatiesMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowAllFloatiesMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowAllFloatiesMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void ShowAllFloatiesMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAllFloatiesMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowAllFloatiesMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowAllFloatiesMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void ShowAllFloatiesMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&unk4);
}
