#include "UpdatePortraitMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UpdatePortraitMessage::s_classInfo = {-1, 0};
unsigned int UpdatePortraitMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];
}

// From src/Messaging/0x00605D60_UpdatePortraitMessage_GetType.cpp
// FUNCTION: 0x00605D60
void *UpdatePortraitMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &UpdatePortraitMessage::s_classInfo;
}

// From src/Messaging/0x00605D90_UpdatePortraitMessage_InitType.cpp
// FUNCTION: 0x00605D90
void UpdatePortraitMessage::InitType()
{
    if ((UpdatePortraitMessage::GetType::s_guard & 1) == 0)
    {
        UpdatePortraitMessage::GetType::s_guard = UpdatePortraitMessage::GetType::s_guard | 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00607B70_UpdatePortraitMessage_Create.cpp
// FUNCTION: 0x00607B70
void *UpdatePortraitMessage::Create()
{
    return new UpdatePortraitMessage;
}

// From src/Messaging/0x0060A5A0_UpdatePortraitMessage_Clone.cpp
// FUNCTION: 0x0060A5A0
void *UpdatePortraitMessage::Clone()
{
    return new UpdatePortraitMessage(*this);
}

// From src/Messaging/0x0060A610_UpdatePortraitMessage_GetName.cpp
// FUNCTION: 0x0060A610
void *UpdatePortraitMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdatePortraitMessage");
    return &s_name;
}
