#include "PCH/GUIPCH.h"
#include "DeleteSaveGameMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo DeleteSaveGameMessage::s_classInfo = {-1, 0};
unsigned int DeleteSaveGameMessage::GetType::s_guard;

// From src/Messaging/0x007731F0_DeleteSaveGameMessage_GetType.cpp
// FUNCTION: 0x007731F0
void *DeleteSaveGameMessage::GetType()
{
    if ((DeleteSaveGameMessage::GetType::s_guard & 1) == 0)
    {
        DeleteSaveGameMessage::GetType::s_guard = DeleteSaveGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773230_DeleteSaveGameMessage_InitType.cpp
// FUNCTION: 0x00773230
void DeleteSaveGameMessage::InitType()
{
    if ((DeleteSaveGameMessage::GetType::s_guard & 1) == 0)
    {
        DeleteSaveGameMessage::GetType::s_guard = DeleteSaveGameMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x0077C100_DeleteSaveGameMessage_Clone.cpp
// FUNCTION: 0x0077C100
void *DeleteSaveGameMessage::Clone()
{
    return new DeleteSaveGameMessage(*this);
}

// From src/Messaging/0x0077C170_DeleteSaveGameMessage_GetName.cpp
// FUNCTION: 0x0077C170
void *DeleteSaveGameMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteSaveGameMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DeleteSaveGameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeleteSaveGameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DeleteSaveGameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DeleteSaveGameMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00609010
void DeleteSaveGameMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&slot);
    input->ReadInt32(&saveKind);
}
