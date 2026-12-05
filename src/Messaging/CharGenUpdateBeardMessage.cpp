// The original translation unit of the object 0x00734460..0x00735B30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "CharGenUpdateBeardMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"
#include <new>

Messages::ClassInfo CharGenUpdateBeardMessage::s_classInfo = {-1, 0};

unsigned int CharGenUpdateBeardMessage::GetType::s_guard;

// From src/Messaging/0x00734460_CharGenUpdateBeardMessage_GetType.cpp
// FUNCTION: 0x00734460
void *CharGenUpdateBeardMessage::GetType()
{
    if ((CharGenUpdateBeardMessage::GetType::s_guard & 1) == 0)
    {
        CharGenUpdateBeardMessage::GetType::s_guard = CharGenUpdateBeardMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x007344A0
inline CharGenUpdateBeardMessage::CharGenUpdateBeardMessage()
{
    beardValue = 0;
}

#pragma inline_depth(0)
void dao_emit_CharGenUpdateBeardMessage_ctor(void *p)
{
    ::new (p) CharGenUpdateBeardMessage();
}
#pragma inline_depth()

// From src/Messaging/0x007344C0_CharGenUpdateBeardMessage_InitType.cpp
// FUNCTION: 0x007344C0
void CharGenUpdateBeardMessage::InitType()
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
    if (s_classInfo.id == -1)
    {
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
    }
}

// FUNCTION: 0x00734520
void CharGenUpdateBeardMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadFloat(&beardValue);
}

// From src/Messaging/0x00735740_CharGenUpdateBeardMessage_Clone.cpp
// FUNCTION: 0x00735740
void *CharGenUpdateBeardMessage::Clone()
{
    return new CharGenUpdateBeardMessage(*this);
}

// From src/Messaging/0x007357B0_CharGenUpdateBeardMessage_GetName.cpp
// FUNCTION: 0x007357B0
void *CharGenUpdateBeardMessage::GetName()
{
    static ECBase::ECString s_name(L"CharGenUpdateBeardMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenUpdateBeardMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUpdateBeardMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUpdateBeardMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenUpdateBeardMessage::vf20(int, int, int, int)
{
}
