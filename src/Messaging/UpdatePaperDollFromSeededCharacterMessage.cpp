#include "UpdatePaperDollFromSeededCharacterMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UpdatePaperDollFromSeededCharacterMessage::s_classInfo = {-1, 0};
unsigned int UpdatePaperDollFromSeededCharacterMessage::GetType::s_guard;

// From
// src/Messaging/0x007FBC70_UpdatePaperDollFromSeededCharacterMessage_Create.cpp
// FUNCTION: 0x007FBC70
void *UpdatePaperDollFromSeededCharacterMessage::Create()
{
    return new UpdatePaperDollFromSeededCharacterMessage();
}

// From
// src/Messaging/0x007FBE40_UpdatePaperDollFromSeededCharacterMessage_GetType.cpp
// FUNCTION: 0x007FBE40
void *UpdatePaperDollFromSeededCharacterMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x007FBE70_UpdatePaperDollFromSeededCharacterMessage_Clone.cpp
// FUNCTION: 0x007FBE70
void *UpdatePaperDollFromSeededCharacterMessage::Clone()
{
    return new UpdatePaperDollFromSeededCharacterMessage(*this);
}

// From
// src/Messaging/0x007FBEE0_UpdatePaperDollFromSeededCharacterMessage_InitType.cpp
// FUNCTION: 0x007FBEE0
void UpdatePaperDollFromSeededCharacterMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From
// src/Messaging/0x007FBF00_UpdatePaperDollFromSeededCharacterMessage_GetName.cpp
// FUNCTION: 0x007FBF00
void *UpdatePaperDollFromSeededCharacterMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdatePaperDollFromSeededCharacterMessage");
    return &s_name;
}
