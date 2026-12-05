#include "PCH/GUIPCH.h"
#include "SetCameraPresetMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SetCameraPresetMessage::s_classInfo = {-1, 0};
unsigned int SetCameraPresetMessage::GetType::s_guard;

// From src/Messaging/0x007B1970_SetCameraPresetMessage_Create.cpp
// FUNCTION: 0x007B1970
void *SetCameraPresetMessage::Create()
{
    return new SetCameraPresetMessage();
}

// From src/Messaging/0x007B1F40_SetCameraPresetMessage_GetType.cpp
// FUNCTION: 0x007B1F40
void *SetCameraPresetMessage::GetType()
{
    if ((SetCameraPresetMessage::GetType::s_guard & 1) == 0)
    {
        SetCameraPresetMessage::GetType::s_guard = SetCameraPresetMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007B1F70_SetCameraPresetMessage_Clone.cpp
// FUNCTION: 0x007B1F70
void *SetCameraPresetMessage::Clone()
{
    return new SetCameraPresetMessage(*this);
}

typedef struct SetCameraPresetMessage::GetType GetTypeGuard;
// From src/Messaging/0x007B1FE0_SetCameraPresetMessage_InitType.cpp
// FUNCTION: 0x007B1FE0
void SetCameraPresetMessage::InitType()
{
    if ((GetTypeGuard::s_guard & 1) == 0)
    {
        GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007B2000_SetCameraPresetMessage_GetName.cpp
// FUNCTION: 0x007B2000
void *SetCameraPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"SetCameraPresetMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SetCameraPresetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&cameraPreset);
}
