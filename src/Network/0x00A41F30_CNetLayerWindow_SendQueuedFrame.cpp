// Candidate for 0x00A41F30 CNetLayerWindow::SendQueuedFrame.

extern unsigned char g_netFrameType; // DAT_00B58E18

class CNetLayerWindow
{
  public:
    int pad0[8];
    unsigned int unk20;
    int pad1[2];
    unsigned int unk2C;
    int pad2[13];
    unsigned short frameQueue[0x464];
    unsigned int unk92C;
    void SendFrame(unsigned char type, unsigned short sequence, unsigned short payload);
    void SendQueuedFrame(unsigned short frameBufferId);
};

// FUNCTION: 0x00A41F30
void CNetLayerWindow::SendQueuedFrame(unsigned short frameBufferId)
{
    unk2C = unk2C + 1;
    frameQueue[unk20 % unk92C] = frameBufferId;
    SendFrame(g_netFrameType, (unsigned short)unk20, frameBufferId);
    unk20 = unk20 + 1;
    if (unk20 > 0xffffu)
        unk20 = 0;
}
