#include "AutoLevelUpMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include <new>

Messages::ClassInfo AutoLevelUpMessage::s_classInfo = {-1, 0};
int AutoLevelUpMessage::GetType::s_guard;

// From src/Messaging/0x0064DC30_AutoLevelUpMessage_AutoLevelUpMessage.cpp
// FUNCTION: 0x0064DC30
inline __declspec(noinline) AutoLevelUpMessage::AutoLevelUpMessage(int value)
{
    this->value = value;
}

AutoLevelUpMessage *dao_emit_AutoLevelUpMessage_ctor(void *mem, int value)
{
    return ::new (mem) AutoLevelUpMessage(value);
}

// From src/Messaging/0x0064DC50_AutoLevelUpMessage_GetType.cpp
// FUNCTION: 0x0064DC50
void *AutoLevelUpMessage::GetType()
{
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        AutoLevelUpMessage::GetType::s_guard = AutoLevelUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064DC90_AutoLevelUpMessage_InitType.cpp
// FUNCTION: 0x0064DC90
void AutoLevelUpMessage::InitType()
{
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        AutoLevelUpMessage::GetType::s_guard = AutoLevelUpMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00652650_AutoLevelUpMessage_Clone.cpp
// FUNCTION: 0x00652650
void *AutoLevelUpMessage::Clone()
{
    return new AutoLevelUpMessage(*this);
}

// From src/Messaging/0x006526C0_AutoLevelUpMessage_GetName.cpp
// FUNCTION: 0x006526C0
void *AutoLevelUpMessage::GetName()
{
    static ECBase::ECString s_name(L"AutoLevelUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AutoLevelUpMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AutoLevelUpMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AutoLevelUpMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AutoLevelUpMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AutoLevelUpMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&value);
}
