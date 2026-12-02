#include "LoadModuleSkipUnauthorizedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo LoadModuleSkipUnauthorizedMessage::s_classInfo = {-1, 0};
unsigned int LoadModuleSkipUnauthorizedMessage::GetType::s_guard;

// From src/Messaging/0x005D4A00_LoadModuleSkipUnauthorizedMessage_GetType.cpp
// FUNCTION: 0x005D4A00
void *LoadModuleSkipUnauthorizedMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005D4A30_LoadModuleSkipUnauthorizedMessage_InitType.cpp
// FUNCTION: 0x005D4A30
void LoadModuleSkipUnauthorizedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x005D4B30_LoadModuleSkipUnauthorizedMessage_Create.cpp
// FUNCTION: 0x005D4B30
void *LoadModuleSkipUnauthorizedMessage::Create()
{
    return new LoadModuleSkipUnauthorizedMessage();
}

// From src/Messaging/0x005D6210_LoadModuleSkipUnauthorizedMessage_Clone.cpp
// FUNCTION: 0x005D6210
void *LoadModuleSkipUnauthorizedMessage::Clone()
{
    return new LoadModuleSkipUnauthorizedMessage(*this);
}

// From src/Messaging/0x005D6280_LoadModuleSkipUnauthorizedMessage_GetName.cpp
// FUNCTION: 0x005D6280
void *LoadModuleSkipUnauthorizedMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadModuleSkipUnauthorizedMessage");
    return (void *)&s_name;
}
