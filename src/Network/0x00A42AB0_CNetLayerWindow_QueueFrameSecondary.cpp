#include "CNetLayerIdQueue.h"  // verified class header (tools/adopt.py)
namespace std {
template<> struct list<unsigned short> {
    void push_back(const unsigned short& id);
};
}

class CNetLayerWindow {
public:
    int pad0[11];
    unsigned int unk2C;
    int pad1[(0x164 - 0x30) / 4];
    CNetLayerIdQueue primaryQueue;
    CNetLayerIdQueue secondaryQueue;
    int pad2[(0x92c - 0x184) / 4];
    unsigned int unk92C;
    int pad3[(0x93c - 0x930) / 4];
    int unk93C;
    void SendQueuedFrame(unsigned short frameBufferId);
    void SendPendingFrames();
    int QueueFrameSecondary(unsigned short frameBufferId);
};

// FUNCTION: 0x00A42AB0
int CNetLayerWindow::QueueFrameSecondary(unsigned short frameBufferId)
{
    if (secondaryQueue.size == 0 && primaryQueue.size == 0 &&
        unk2C < unk92C && unk93C == 0) {
        SendQueuedFrame(frameBufferId);
    }
    ((std::list<unsigned short>*)&secondaryQueue)->push_back(frameBufferId);
    SendPendingFrames();
    return 1;
}
