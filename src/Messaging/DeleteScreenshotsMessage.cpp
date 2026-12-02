// The original translation unit of the object 0x00720820..0x00720940 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "DeleteScreenshotsMessage.h"
#include "ECBase/ECString.h"

#include "UploadScreenshotsMessage.h"

#include "SelectNoneAllScreenshotsMessage.h"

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
