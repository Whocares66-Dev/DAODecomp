// Candidate for 0x0067A370 CCArea::HandleMessage_OnMinimapScaleChangedMessage. Check: python tools/daocheck.py <this file>
#include "CCArea.h"
#include "OnMinimapScaleChangedMessage.h"

// FUNCTION: 0x0067A370
bool CCArea::HandleMessage_OnMinimapScaleChangedMessage(const OnMinimapScaleChangedMessage* msg)
{
    minimapScale = msg->unk4;
    return true;
}
