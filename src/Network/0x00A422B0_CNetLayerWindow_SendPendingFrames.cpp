#include "CNetLayerIdQueue.h"  // verified class header (tools/adopt.py)


#include "CNetLayerWindow.h"


// FUNCTION: 0x00A422B0
void CNetLayerWindow::SendPendingFrames()
{
    if (unk2C < unk92C && unk93C == 0) {
        if (unk20 % unk92C == 0 && secondaryQueue.ids.size() != 0) {
            unsigned short id = secondaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (primaryQueue.ids.size() != 0 && unk2C < unk92C && unk93C == 0) {
            unsigned short id = primaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (secondaryQueue.ids.size() != 0 && unk2C < unk92C && unk93C == 0) {
            unsigned short id = secondaryQueue.PopFront();
            SendQueuedFrame(id);
        }
    }
}
