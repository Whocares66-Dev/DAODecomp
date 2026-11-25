#include <CNetLayer.h>


// FUNCTION: 0x00A41C90
int CNetLayerWindow::FlushQueuedFrames()
{
    layer->QueueFrame(unkC, 1, &frame1, unk928, 1);
    unsigned int flags = unk4C;
    unk928 = 0;
    if ((flags & 7) == 0) {
        layer->QueueFrame(unkC, 0, &frame0, unk924, 1);
        unk924 = 0;
    }
    unk4C = unk4C + 1;
    StartSendTimer();
    return 1;
}
