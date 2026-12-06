#include "PCH/GUIPCH.h"
#include "ClearNewlyAcquiredFlagMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ClearNewlyAcquiredFlagMessage::s_classInfo = {-1, 0};
unsigned int ClearNewlyAcquiredFlagMessage::GetType::s_guard;

// From src/Messaging/0x00730FC0_ClearNewlyAcquiredFlagMessage_GetType.cpp
// FUNCTION: 0x00730FC0
void *ClearNewlyAcquiredFlagMessage::GetType()
{

    if ((ClearNewlyAcquiredFlagMessage::GetType::s_guard & 1) == 0)
    {
        ClearNewlyAcquiredFlagMessage::GetType::s_guard = ClearNewlyAcquiredFlagMessage::GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
    return &s_classInfo;
}

// From src/Messaging/0x00730FF0_ClearNewlyAcquiredFlagMessage_Clone.cpp
// FUNCTION: 0x00730FF0
void *ClearNewlyAcquiredFlagMessage::Clone()
{
    return new ClearNewlyAcquiredFlagMessage(*this);
}

// From src/Messaging/0x00731060_ClearNewlyAcquiredFlagMessage_InitType.cpp
// FUNCTION: 0x00731060
void ClearNewlyAcquiredFlagMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
    }
}

// From src/Messaging/0x00731080_ClearNewlyAcquiredFlagMessage_GetName.cpp
// FUNCTION: 0x00731080
void *ClearNewlyAcquiredFlagMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearNewlyAcquiredFlagMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void ClearNewlyAcquiredFlagMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&itemId);
}
