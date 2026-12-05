#include "PCH/GUIPCH.h"
#include "HideAlertMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo HideAlertMessage::s_classInfo = {-1, 0};
unsigned int HideAlertMessage::GetType::s_guard;

// From src/Messaging/0x0062EEE0_HideAlertMessage_GetType.cpp
// FUNCTION: 0x0062EEE0
void *HideAlertMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0062EF10_HideAlertMessage_InitType.cpp
// FUNCTION: 0x0062EF10
void HideAlertMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0062EFE0_HideAlertMessage_Create.cpp
// FUNCTION: 0x0062EFE0
void *HideAlertMessage::Create()
{
    return new HideAlertMessage();
}

// From src/Messaging/0x0062F3A0_HideAlertMessage_Clone.cpp
// FUNCTION: 0x0062F3A0
void *HideAlertMessage::Clone()
{
    HideAlertMessage *p = new HideAlertMessage(*this);
    return p;
}

// From src/Messaging/0x0062F410_HideAlertMessage_GetName.cpp
// FUNCTION: 0x0062F410
void *HideAlertMessage::GetName()
{
    static ECBase::ECString s_name(L"HideAlertMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void HideAlertMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&alertType);
}
