#include "LoadGameMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo LoadGameMessage::s_classInfo = {-1, 0};
unsigned int LoadGameMessage::GetType::s_guard;

// From src/Messaging/0x006169F0_LoadGameMessage_GetType.cpp
// FUNCTION: 0x006169F0
void *LoadGameMessage::GetType()
{
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard = LoadGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00616A30_LoadGameMessage_InitType.cpp
// FUNCTION: 0x00616A30
void LoadGameMessage::InitType()
{
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard = LoadGameMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00616B10_LoadGameMessage_Clone.cpp
// FUNCTION: 0x00616B10
void *LoadGameMessage::Clone()
{
    return new LoadGameMessage(*this);
}

// From src/Messaging/0x00616B80_LoadGameMessage_GetName.cpp
// FUNCTION: 0x00616B80
void *LoadGameMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadGameMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void LoadGameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadGameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadGameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void LoadGameMessage::vf20(int, int, int, int)
{
}

#include "Messages/DataStream.h"

// the exe folds this body with 0x00609010
void LoadGameMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&slot);
    input->ReadInt32(&saveKind);
}
