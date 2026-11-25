#include "SaveLoadProxy.h"
#include "SetSaveLoadModeMessage.h"


// FUNCTION: 0x006D1C40
bool SaveLoadProxy::HandleMessage_SetSaveLoadModeMessage(const SetSaveLoadModeMessage& message)
{
    SetMode(message.unk4);
    return true;
}
