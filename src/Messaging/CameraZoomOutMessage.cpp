#include "CameraZoomOutMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo CameraZoomOutMessage::s_classInfo = {-1, 0};
unsigned int CameraZoomOutMessage::GetType::s_guard;

// From src/Messaging/0x0070AC30_CameraZoomOutMessage_GetType.cpp
// FUNCTION: 0x0070AC30
void *CameraZoomOutMessage::GetType()
{
    if ((CameraZoomOutMessage::GetType::s_guard & 1) == 0)
    {
        CameraZoomOutMessage::GetType::s_guard = CameraZoomOutMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CameraZoomOutMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CameraZoomOutMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CameraZoomOutMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CameraZoomOutMessage::vf20(int,int,int,int)
{}
