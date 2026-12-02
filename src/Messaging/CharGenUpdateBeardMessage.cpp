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
