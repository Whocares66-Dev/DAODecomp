#include "CameraZoomOutMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CameraZoomOutMessage::s_classInfo = {-1, 0};
unsigned int CameraZoomOutMessage::GetType::s_guard;

// From src/Messaging/0x0070AC30_CameraZoomOutMessage_GetType.cpp
// FUNCTION: 0x0070AC30
void *CameraZoomOutMessage::GetType()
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

// From src/Messaging/0x00774CA0_CameraZoomOutMessage_InitType.cpp
// FUNCTION: 0x00774CA0
void CameraZoomOutMessage::InitType()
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
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00778210_CameraZoomOutMessage_Create.cpp
// FUNCTION: 0x00778210
void *CameraZoomOutMessage::Create()
{
    return new CameraZoomOutMessage();
}

// From src/Messaging/0x0077E6C0_CameraZoomOutMessage_Clone.cpp
// FUNCTION: 0x0077E6C0
void *CameraZoomOutMessage::Clone()
{
    return new CameraZoomOutMessage(*this);
}

// From src/Messaging/0x0077E730_CameraZoomOutMessage_GetName.cpp
// FUNCTION: 0x0077E730
void *CameraZoomOutMessage::GetName()
{
    static ECBase::ECString s_name(L"CameraZoomOutMessage");
    return &s_name;
}
