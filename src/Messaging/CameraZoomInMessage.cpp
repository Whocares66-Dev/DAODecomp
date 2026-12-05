// The original translation unit of the object 0x00774C40..0x0077E6C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "CameraZoomInMessage.h"
#include "ECBase/ECString.h"
#include "CameraZoomOutMessage.h"
#include "PerformAbilityOnTargetUnderCursorMessage.h"

Messages::ClassInfo CameraZoomInMessage::s_classInfo = {-1, 0};

unsigned int CameraZoomInMessage::GetType::s_guard;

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

// From
// src/Messaging/0x00774D00_PerformAbilityOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x00774D00
void PerformAbilityOnTargetUnderCursorMessage::InitType()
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CameraZoomInMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CameraZoomInMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CameraZoomInMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void CameraZoomInMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void CameraZoomInMessage::vf20(int, int, int, int)
{
}
