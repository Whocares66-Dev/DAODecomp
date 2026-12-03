#include "SetGameModeMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetGameModeMessage::s_classInfo = {-1, 0};
unsigned int SetGameModeMessage::GetType::s_guard;

// From src/Messaging/0x00771540_SetGameModeMessage_GetType.cpp
// FUNCTION: 0x00771540
void *SetGameModeMessage::GetType()
{
    if ((SetGameModeMessage::GetType::s_guard & 1) == 0)
    {
        SetGameModeMessage::GetType::s_guard = SetGameModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771580_SetGameModeMessage_InitType.cpp
// FUNCTION: 0x00771580
void SetGameModeMessage::InitType()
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
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00776750_SetGameModeMessage_Create.cpp
// FUNCTION: 0x00776750
void *SetGameModeMessage::Create()
{
    return new SetGameModeMessage();
}

// From src/Messaging/0x00779A70_SetGameModeMessage_Clone.cpp
// FUNCTION: 0x00779A70
void *SetGameModeMessage::Clone()
{
    return new SetGameModeMessage(*this);
}

// From src/Messaging/0x00779AE0_SetGameModeMessage_GetName.cpp
// FUNCTION: 0x00779AE0
void *SetGameModeMessage::GetName()
{
    static ECBase::ECString s_name(L"SetGameModeMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetGameModeMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SetGameModeMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetGameModeMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetGameModeMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetGameModeMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SetGameModeMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&gameMode);
}
