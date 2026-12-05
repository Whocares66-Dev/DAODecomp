// The original translation unit of the object 0x00720820..0x00720A70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "DeleteScreenshotsMessage.h"
#include "ECBase/ECString.h"

#include "UploadScreenshotsMessage.h"

#include "SelectNoneAllScreenshotsMessage.h"

Messages::ClassInfo DeleteScreenshotsMessage::s_classInfo = {-1, 0};

unsigned int DeleteScreenshotsMessage::GetType::s_guard;

// From src/Messaging/0x00720820_DeleteScreenshotsMessage_Create.cpp
// FUNCTION: 0x00720820
Messages::Message *DeleteScreenshotsMessage::Create()
{
    return new DeleteScreenshotsMessage();
}

// From src/Messaging/0x00720880_UploadScreenshotsMessage_Create.cpp
// FUNCTION: 0x00720880
void *UploadScreenshotsMessage::Create()
{
    return new UploadScreenshotsMessage();
}

// From src/Messaging/0x007208E0_SelectNoneAllScreenshotsMessage_Create.cpp
// FUNCTION: 0x007208E0
void *SelectNoneAllScreenshotsMessage::Create()
{
    return new SelectNoneAllScreenshotsMessage();
}

// From src/Messaging/0x00720940_DeleteScreenshotsMessage_GetType.cpp
// FUNCTION: 0x00720940
void *DeleteScreenshotsMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00720970_DeleteScreenshotsMessage_Clone.cpp
// FUNCTION: 0x00720970
void *DeleteScreenshotsMessage::Clone()
{
    return new DeleteScreenshotsMessage(*this);
}

// From src/Messaging/0x007209E0_DeleteScreenshotsMessage_InitType.cpp
// FUNCTION: 0x007209E0
void DeleteScreenshotsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00720A00_DeleteScreenshotsMessage_GetName.cpp
// FUNCTION: 0x00720A00
void *DeleteScreenshotsMessage::GetName()
{
    static ECBase::ECString s_name(L"DeleteScreenshotsMessage");
    return &s_name;
}
