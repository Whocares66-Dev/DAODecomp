#include "PCH/GUIPCH.h"
#include "ValidateActionMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ValidateActionMessage::s_classInfo = {-1, 0};
unsigned int ValidateActionMessage::GetType::s_guard;

void FUN_00AD8660();

// From src/Messaging/0x007AC340_ValidateActionMessage_GetType.cpp
// FUNCTION: 0x007AC340
void *ValidateActionMessage::GetType()
{
    if ((ValidateActionMessage::GetType::s_guard & 1) == 0)
    {
        ValidateActionMessage::GetType::s_guard = ValidateActionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC380_ValidateActionMessage_InitType.cpp
// FUNCTION: 0x007AC380
void ValidateActionMessage::InitType()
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

// From src/Messaging/0x007ACBC0_ValidateActionMessage_Clone.cpp
// FUNCTION: 0x007ACBC0
void *ValidateActionMessage::Clone()
{
    return new ValidateActionMessage(*this);
}

// From src/Messaging/0x007ACC30_ValidateActionMessage_GetName.cpp
// FUNCTION: 0x007ACC30
void *ValidateActionMessage::GetName()
{
    static ECBase::ECString s_name(L"ValidateActionMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ValidateActionMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ValidateActionMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ValidateActionMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ValidateActionMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void ValidateActionMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&data4);
}
