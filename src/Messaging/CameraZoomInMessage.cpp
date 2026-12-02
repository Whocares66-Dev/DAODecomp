#include "CameraZoomInMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CameraZoomInMessage::s_classInfo = {-1, 0};
unsigned int CameraZoomInMessage::GetType::s_guard;

// From src/Messaging/0x0070ABF0_CameraZoomInMessage_GetType.cpp
// FUNCTION: 0x0070ABF0
void *CameraZoomInMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00774C40_CameraZoomInMessage_InitType.cpp
// FUNCTION: 0x00774C40
void CameraZoomInMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007781B0_CameraZoomInMessage_Create.cpp
// FUNCTION: 0x007781B0
Messages::Message *CameraZoomInMessage::Create()
{
    return new CameraZoomInMessage();
}

// From src/Messaging/0x0077E5E0_CameraZoomInMessage_Clone.cpp
// FUNCTION: 0x0077E5E0
void *CameraZoomInMessage::Clone()
{
    return new CameraZoomInMessage(*this);
}

// From src/Messaging/0x0077E650_CameraZoomInMessage_GetName.cpp
// FUNCTION: 0x0077E650
void *CameraZoomInMessage::GetName()
{
    static unsigned int s_guard;
    static ECBase::ECString s_name(L"CameraZoomInMessage");
    return &s_name;
}
