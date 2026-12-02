#include "ShowBookContentsMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowBookContentsMessage::s_classInfo = {-1, 0};
unsigned int ShowBookContentsMessage::GetType::s_guard;

// From src/Messaging/0x00716A50_ShowBookContentsMessage_Create.cpp
// FUNCTION: 0x00716A50
Messages::Message *ShowBookContentsMessage::Create()
{
    return new ShowBookContentsMessage();
}

// From src/Messaging/0x00716BD0_ShowBookContentsMessage_GetType.cpp
// FUNCTION: 0x00716BD0
void *ShowBookContentsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00716C00_ShowBookContentsMessage_Clone.cpp
// FUNCTION: 0x00716C00
void *ShowBookContentsMessage::Clone()
{
    return new ShowBookContentsMessage(*this);
}

// From src/Messaging/0x00716C70_ShowBookContentsMessage_InitType.cpp
// FUNCTION: 0x00716C70
void ShowBookContentsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00716C90_ShowBookContentsMessage_GetName.cpp
// FUNCTION: 0x00716C90
void *ShowBookContentsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowBookContentsMessage");
    return &s_name;
}
