#include "CNetLayerIdQueue.h"  // verified class header (tools/adopt.py)
// the exe calls push_back out of line
template<> void std::list<unsigned short>::push_back(const unsigned short&);
class CNetLayerWindow {
public:
    int pad0[11];
    unsigned int unk2C;
    int pad1[(0x164 - 0x30) / 4];
    CNetLayerIdQueue primaryQueue;
    int pad2[(0x92c - 0x174) / 4];
    unsigned int unk92C;
    int pad3[(0x93c - 0x930) / 4];
    int unk93C;
    void SendQueuedFrame(unsigned short frameBufferId);
    void SendPendingFrames();
    int QueueFramePrimary(unsigned short frameBufferId);
};

// FUNCTION: 0x00A42A50
int CNetLayerWindow::QueueFramePrimary(unsigned short frameBufferId)
{
    if (primaryQueue.ids.size() == 0 && unk2C < unk92C && unk93C == 0) {
        SendQueuedFrame(frameBufferId);
        return 1;
    }
    primaryQueue.ids.push_back(frameBufferId);
    SendPendingFrames();
    return 1;
}

