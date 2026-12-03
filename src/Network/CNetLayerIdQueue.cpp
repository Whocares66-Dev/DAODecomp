#include "CNetLayerIdQueue.h"
#include "CNetLayerWindow.h"

extern const unsigned int DAT_00B58E18;

// FUNCTION: 0x00A41FE0
CNetLayerIdQueue::CNetLayerIdQueue(unsigned short tag)
{
    ids.defaultValue = tag;
}

// FUNCTION: 0x00A42010
unsigned short CNetLayerIdQueue::PopFront()
{
    if (!ids.empty())
    {
        unsigned short result = ids.std::list<unsigned short>::front();
        ids.pop_front();
        return result;
    }
    return ids.defaultValue;
}

// FUNCTION: 0x00A41F30
void CNetLayerWindow::SendQueuedFrame(unsigned short frameBufferId)
{
    unk2C = unk2C + 1;
    slotFrameIds[unk20 % windowSize] = frameBufferId;
    SendFrame((unsigned char)DAT_00B58E18, (unsigned short)unk20, frameBufferId);
    unk20 = unk20 + 1;
    if (unk20 > 0xffffu)
        unk20 = 0;
}

// FUNCTION: 0x00A42060
CNetLayerWindow::CNetLayerWindow() : primaryQueue(0), secondaryQueue(0), unk184(0), unk194(0)
{
    deflStream = 0;
    inflStream = 0;
    unk0 = 1;
    Reset(0);
}
