#include "HideBookFrontMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideBookFrontMessage::s_classInfo = {-1, 0};
unsigned int HideBookFrontMessage::GetType::s_guard;

// From src/Messaging/0x00716B10_HideBookFrontMessage_Create.cpp
// FUNCTION: 0x00716B10
void *HideBookFrontMessage::Create()
{
    return new HideBookFrontMessage();
}

// From src/Messaging/0x00716E30_HideBookFrontMessage_GetType.cpp
// FUNCTION: 0x00716E30
void *HideBookFrontMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00716E60_HideBookFrontMessage_Clone.cpp
// FUNCTION: 0x00716E60
void *HideBookFrontMessage::Clone()
{
    return new HideBookFrontMessage(*this);
}

// From src/Messaging/0x00716ED0_HideBookFrontMessage_InitType.cpp
// FUNCTION: 0x00716ED0
void HideBookFrontMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00716EF0_HideBookFrontMessage_GetName.cpp
// FUNCTION: 0x00716EF0
void *HideBookFrontMessage::GetName()
{
    static ECBase::ECString s_name(L"HideBookFrontMessage");
    return &s_name;
}
