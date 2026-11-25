#include "CNetLayerIdQueue.h"  // verified class header (tools/adopt.py)
// the exe calls push_back out of line
template<> void std::list<unsigned short>::push_back(const unsigned short&);
#include "CNetLayerWindow.h"


// FUNCTION: 0x00A42AB0
int CNetLayerWindow::QueueFrameSecondary(unsigned short frameBufferId)
{
    if (secondaryQueue.ids.size() == 0 && primaryQueue.ids.size() == 0 &&
        unk2C < unk92C && unk93C == 0) {
        SendQueuedFrame(frameBufferId);
    }
    secondaryQueue.ids.push_back(frameBufferId);
    SendPendingFrames();
    return 1;
}
