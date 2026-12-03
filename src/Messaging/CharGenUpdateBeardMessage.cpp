// The original translation unit of the object 0x00735740..0x00735B30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CharGenUpdateBeardMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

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

// FUNCTION: 0x00734520
void CharGenUpdateBeardMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadFloat(&unk4);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CharGenUpdateBeardMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUpdateBeardMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CharGenUpdateBeardMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CharGenUpdateBeardMessage::vf20(int,int,int,int)
{}
