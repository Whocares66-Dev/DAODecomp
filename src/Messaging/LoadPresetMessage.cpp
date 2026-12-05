#include "PCH/GUIPCH.h"
#include "LoadPresetMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

Messages::ClassInfo LoadPresetMessage::s_classInfo = {-1, 0};
unsigned int LoadPresetMessage::GetType::s_guard;

// From src/Messaging/0x007AC0C0_LoadPresetMessage_GetType.cpp
// FUNCTION: 0x007AC0C0
void *LoadPresetMessage::GetType()
{
    if ((LoadPresetMessage::GetType::s_guard & 1) == 0)
    {
        LoadPresetMessage::GetType::s_guard = LoadPresetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC100_LoadPresetMessage_InitType.cpp
// FUNCTION: 0x007AC100
void LoadPresetMessage::InitType()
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

// From src/Messaging/0x007AC840_LoadPresetMessage_Clone.cpp
// FUNCTION: 0x007AC840
void *LoadPresetMessage::Clone()
{
    return new LoadPresetMessage(*this);
}

// From src/Messaging/0x007AC8B0_LoadPresetMessage_GetName.cpp
// FUNCTION: 0x007AC8B0
void *LoadPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadPresetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void LoadPresetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadPresetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadPresetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void LoadPresetMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00609010
void LoadPresetMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&presetIndex);
    input->ReadInt32(&presetType);
}
