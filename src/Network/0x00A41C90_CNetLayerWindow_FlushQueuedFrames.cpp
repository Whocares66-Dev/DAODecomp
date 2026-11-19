class CNetLayer {
public:
    int QueueFrame(int connection, int channel, void* frame, unsigned int length, int flags);
};

class CNetLayerWindow {
public:
    int unk0;
    CNetLayer* layer;
    int unk8;
    int unkC;
    int pad10[15];
    unsigned int unk4C;
    int pad50[85];
    int unk1A4;
    int pad1A8[239];
    int unk564;
    int pad568[239];
    unsigned int unk924;
    unsigned int unk928;
    void StartSendTimer();
    int FlushQueuedFrames();
};

// FUNCTION: 0x00A41C90
int CNetLayerWindow::FlushQueuedFrames()
{
    layer->QueueFrame(unkC, 1, &unk564, unk928, 1);
    unsigned int flags = unk4C;
    unk928 = 0;
    if ((flags & 7) == 0) {
        layer->QueueFrame(unkC, 0, &unk1A4, unk924, 1);
        unk924 = 0;
    }
    unk4C = unk4C + 1;
    StartSendTimer();
    return 1;
}
