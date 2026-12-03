#include "CameraZoomOutMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CameraZoomOutMessage::s_classInfo = {-1, 0};
unsigned int CameraZoomOutMessage::GetType::s_guard;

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
