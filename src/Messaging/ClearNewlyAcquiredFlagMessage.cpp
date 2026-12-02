#include "ClearNewlyAcquiredFlagMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ClearNewlyAcquiredFlagMessage::s_classInfo = {-1, 0};
unsigned int ClearNewlyAcquiredFlagMessage::GetType::s_guard;

// From src/Messaging/0x007308D0_ClearNewlyAcquiredFlagMessage_Create.cpp
// FUNCTION: 0x007308D0
void *ClearNewlyAcquiredFlagMessage::Create()
{
    return new ClearNewlyAcquiredFlagMessage();
}

// From src/Messaging/0x00730FC0_ClearNewlyAcquiredFlagMessage_GetType.cpp
// FUNCTION: 0x00730FC0
void *ClearNewlyAcquiredFlagMessage::GetType()
{
    static unsigned int s_guard;

    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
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
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00731080_ClearNewlyAcquiredFlagMessage_GetName.cpp
// FUNCTION: 0x00731080
void *ClearNewlyAcquiredFlagMessage::GetName()
{
    static ECBase::ECString s_name(L"ClearNewlyAcquiredFlagMessage");
    return &s_name;
}
