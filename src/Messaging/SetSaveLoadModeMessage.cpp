#include "SetSaveLoadModeMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetSaveLoadModeMessage::s_classInfo = {-1, 0};
unsigned int SetSaveLoadModeMessage::GetType::s_guard;

// From src/Messaging/0x00773150_SetSaveLoadModeMessage_GetType.cpp
// FUNCTION: 0x00773150
void *SetSaveLoadModeMessage::GetType()
{
    if ((SetSaveLoadModeMessage::GetType::s_guard & 1) == 0)
    {
        SetSaveLoadModeMessage::GetType::s_guard = SetSaveLoadModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00773190_SetSaveLoadModeMessage_InitType.cpp
// FUNCTION: 0x00773190
void SetSaveLoadModeMessage::InitType()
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

// From src/Messaging/0x00777AE0_SetSaveLoadModeMessage_Create.cpp
// FUNCTION: 0x00777AE0
void *SetSaveLoadModeMessage::Create()
{
    return new SetSaveLoadModeMessage();
}

// From src/Messaging/0x0077C020_SetSaveLoadModeMessage_Clone.cpp
// FUNCTION: 0x0077C020
void *SetSaveLoadModeMessage::Clone()
{
    return new SetSaveLoadModeMessage(*this);
}

// From src/Messaging/0x0077C090_SetSaveLoadModeMessage_GetName.cpp
// FUNCTION: 0x0077C090
void *SetSaveLoadModeMessage::GetName()
{
    static ECBase::ECString s_name(L"SetSaveLoadModeMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetSaveLoadModeMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetSaveLoadModeMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetSaveLoadModeMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetSaveLoadModeMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SetSaveLoadModeMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&saveLoadMode);
}
