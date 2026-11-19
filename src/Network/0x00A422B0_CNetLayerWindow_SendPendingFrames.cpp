class CNetLayerIdQueue {
public:
    int unk0;
    int unk4;
    unsigned int size;
    int unkC;
    unsigned short PopFront();
};

class CNetLayerWindow {
public:
    int pad0[0x20 / 4];
    unsigned int unk20;
    int pad1[(0x2c - 0x24) / 4];
    unsigned int unk2C;
    int pad2[(0x164 - 0x30) / 4];
    CNetLayerIdQueue primaryQueue;
    CNetLayerIdQueue secondaryQueue;
    int pad3[(0x92c - 0x184) / 4];
    unsigned int unk92C;
    int pad4[(0x93c - 0x930) / 4];
    unsigned int unk93C;
    void SendQueuedFrame(unsigned short frameBufferId);
    void SendPendingFrames();
};

// FUNCTION: 0x00A422B0
void CNetLayerWindow::SendPendingFrames()
{
    if (unk2C < unk92C && unk93C == 0) {
        if (unk20 % unk92C == 0 && secondaryQueue.size != 0) {
            unsigned short id = secondaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (primaryQueue.size != 0 && unk2C < unk92C && unk93C == 0) {
            unsigned short id = primaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (secondaryQueue.size != 0 && unk2C < unk92C && unk93C == 0) {
            unsigned short id = secondaryQueue.PopFront();
            SendQueuedFrame(id);
        }
    }
}
