// The original translation unit of the object 0x005D4AC0..0x005D4CF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUIDialogResultMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

#include "LoadModuleSkipUnauthorizedMessage.h"

// From src/Messaging/0x005D4AC0_GUIDialogResultMessage_Create.cpp
// FUNCTION: 0x005D4AC0
void *GUIDialogResultMessage::Create()
{
    return new GUIDialogResultMessage();
}

// From src/Messaging/0x005D4B30_LoadModuleSkipUnauthorizedMessage_Create.cpp
// FUNCTION: 0x005D4B30
void *LoadModuleSkipUnauthorizedMessage::Create()
{
    return new LoadModuleSkipUnauthorizedMessage();
}
