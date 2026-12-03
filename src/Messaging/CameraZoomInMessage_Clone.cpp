// The original translation unit of the object 0x0077E5E0..0x0077E6C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CameraZoomInMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CameraZoomInMessage::s_classInfo = {-1, 0};

unsigned int CameraZoomInMessage::GetType::s_guard;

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
