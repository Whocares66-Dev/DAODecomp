struct SaveLoadModeMessage {
    int pad0;
    int mode;
};

#include "SaveLoadProxy.h"


// FUNCTION: 0x006D1C40
bool SaveLoadProxy::HandleMessage_SetSaveLoadModeMessage(SaveLoadModeMessage* message)
{
    SetMode(message->mode);
    return true;
}
