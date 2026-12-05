// The original translation unit of the object 0x00716A50..0x00716D00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ShowBookContentsMessage.h"
#include "ECBase/ECString.h"

#include "ShowBookFrontMessage.h"

#include "HideBookFrontMessage.h"

#include "HideBookBackMessage.h"

Messages::ClassInfo ShowBookContentsMessage::s_classInfo = {-1, 0};

unsigned int ShowBookContentsMessage::GetType::s_guard;

// From src/Messaging/0x00716A50_ShowBookContentsMessage_Create.cpp
// FUNCTION: 0x00716A50
Messages::Message *ShowBookContentsMessage::Create()
{
    return new ShowBookContentsMessage();
}

// From src/Messaging/0x00716AB0_ShowBookFrontMessage_Create.cpp
// FUNCTION: 0x00716AB0
void *ShowBookFrontMessage::Create()
{
    return new ShowBookFrontMessage();
}

// From src/Messaging/0x00716B10_HideBookFrontMessage_Create.cpp
// FUNCTION: 0x00716B10
void *HideBookFrontMessage::Create()
{
    return new HideBookFrontMessage();
}

// From src/Messaging/0x00716B70_HideBookBackMessage_Create.cpp
// FUNCTION: 0x00716B70
Messages::Message *HideBookBackMessage::Create()
{
    return new HideBookBackMessage();
}

// From src/Messaging/0x00716BD0_ShowBookContentsMessage_GetType.cpp
// FUNCTION: 0x00716BD0
void *ShowBookContentsMessage::GetType()
{
    if ((ShowBookContentsMessage::GetType::s_guard & 1) == 0)
    {
        ShowBookContentsMessage::GetType::s_guard = ShowBookContentsMessage::GetType::s_guard | 1;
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
