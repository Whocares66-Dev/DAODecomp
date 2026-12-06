// Seeded character messages (0x007FBC10..0x007FBF00): both messages share their Create() wave here.

#include "PCH/GUIPCH.h"
#include "LoadSeededCharactersMessage.h"
#include "ECBase/ECString.h"
#include "UpdatePaperDollFromSeededCharacterMessage.h"
#include "Messages/DataStream.h"

// The original translation unit of the object 0x007FBC10..0x007FBE40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

Messages::ClassInfo LoadSeededCharactersMessage::s_classInfo = {-1, 0};

unsigned int LoadSeededCharactersMessage::GetType::s_guard;

// From src/Messaging/0x007FBC10_LoadSeededCharactersMessage_Create.cpp
// FUNCTION: 0x007FBC10
void *LoadSeededCharactersMessage::Create()
{
    return new LoadSeededCharactersMessage();
}

// From
// src/Messaging/0x007FBC70_UpdatePaperDollFromSeededCharacterMessage_Create.cpp
// FUNCTION: 0x007FBC70
void *UpdatePaperDollFromSeededCharacterMessage::Create()
{
    return new UpdatePaperDollFromSeededCharacterMessage();
}

// From src/Messaging/0x007FBCF0_LoadSeededCharactersMessage_GetType.cpp
// FUNCTION: 0x007FBCF0
void *LoadSeededCharactersMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007FBD20_LoadSeededCharactersMessage_Clone.cpp
// FUNCTION: 0x007FBD20
void *LoadSeededCharactersMessage::Clone()
{
    return new LoadSeededCharactersMessage(*this);
}

// From src/Messaging/0x007FBD90_LoadSeededCharactersMessage_InitType.cpp
// FUNCTION: 0x007FBD90
void LoadSeededCharactersMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007FBDB0_LoadSeededCharactersMessage_GetName.cpp
// FUNCTION: 0x007FBDB0
void *LoadSeededCharactersMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadSeededCharactersMessage");
    return &s_name;
}

Messages::ClassInfo UpdatePaperDollFromSeededCharacterMessage::s_classInfo = {-1, 0};
unsigned int UpdatePaperDollFromSeededCharacterMessage::GetType::s_guard;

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

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void UpdatePaperDollFromSeededCharacterMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&characterIndex);
}
