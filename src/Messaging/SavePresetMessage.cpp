#include "PCH/GUIPCH.h"
#include "SavePresetMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SavePresetMessage::s_classInfo = {-1, 0};
unsigned int SavePresetMessage::GetType::s_guard;

// From src/Messaging/0x007AC160_SavePresetMessage_GetType.cpp
// FUNCTION: 0x007AC160
void *SavePresetMessage::GetType()
{
    if ((SavePresetMessage::GetType::s_guard & 1) == 0)
    {
        SavePresetMessage::GetType::s_guard = SavePresetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC1A0_SavePresetMessage_InitType.cpp
// FUNCTION: 0x007AC1A0
void SavePresetMessage::InitType()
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

// From src/Messaging/0x007AC920_SavePresetMessage_Clone.cpp
// FUNCTION: 0x007AC920
void *SavePresetMessage::Clone()
{
    return new SavePresetMessage(*this);
}

// From src/Messaging/0x007AC990_SavePresetMessage_GetName.cpp
// FUNCTION: 0x007AC990
void *SavePresetMessage::GetName()
{
    static ECBase::ECString s_name(L"SavePresetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SavePresetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SavePresetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SavePresetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SavePresetMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SavePresetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&presetIndex);
}
