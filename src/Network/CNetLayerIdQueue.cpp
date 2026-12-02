#include "CNetLayerIdQueue.h"
#include "CNetLayerWindow.h"

// FUNCTION: 0x00A41FE0
CNetLayerIdQueue::CNetLayerIdQueue(unsigned short tag)
{
    ids.unkC = tag;
}

// FUNCTION: 0x00A42010
unsigned short CNetLayerIdQueue::PopFront()
{
    if (!ids.empty())
    {
        unsigned short result = ids.front();
        ids.pop_front();
        return result;
    }
    return ids.unkC;
}

// From src/Network/0x00A41F30_CNetLayerWindow_SendQueuedFrame.cpp
// Candidate for 0x00A41F30 CNetLayerWindow::SendQueuedFrame.

extern unsigned char g_netFrameType; // DAT_00B58E18

// FUNCTION: 0x00A41F30
void CNetLayerWindow::SendQueuedFrame(unsigned short frameBufferId)
{
    unk2C = unk2C + 1;
    a64[unk20 % unk92C] = frameBufferId;
    SendFrame(g_netFrameType, (unsigned short)unk20, (void *)frameBufferId);
    unk20 = unk20 + 1;
    if (unk20 > 0xffffu)
        unk20 = 0;
}
