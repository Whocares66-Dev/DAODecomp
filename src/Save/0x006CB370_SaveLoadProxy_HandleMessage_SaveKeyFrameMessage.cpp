// Candidate for 0x006CB370 SaveLoadProxy::HandleMessage_SaveKeyFrameMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "SaveLoadProxy.h"
#include "SaveKeyFrameMessage.h"


// FUNCTION: 0x006CB370
bool SaveLoadProxy::HandleMessage_SaveKeyFrameMessage(const SaveKeyFrameMessage&)
{
    keyFrameSeconds = 0;
    return true;
}
