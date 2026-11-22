// CNetLayerInternal.h declares this additional member for the same pool.
// Keep the declaration local until the shared pool header includes it.
#define GetFirstUsedId(args) GetFirstUsedId(args); unsigned short AllocateId(int noLock)
#include "CNetLayerBufferPool.h"  // verified class header (tools/adopt.py)
#undef GetFirstUsedId

class CNetLayerWindow {
public:
    int QueueFramePrimary(unsigned short frameBufferId);
    int QueueFrameSecondary(unsigned short frameBufferId);
private:
    int pad0[0x950 / 4];
};

extern unsigned short DAT_00B58EA8;

#define DAOH_HAS_CNetLayerWindow
#include <CNetLayer.h>

// FUNCTION: 0x00A33370
int CNetLayer::QueueFrame(int connection, int channel, void* frame, unsigned int length, int flags)
{
    if (length == 0)
        return 0;
    unsigned short id = bufferPool->AllocateId(1);
    if (id == DAT_00B58EA8)
        return 0;
    if (bufferPool->SetData(id, frame, length, 0, 1, 0) == 0)
        return 0;
    bufferPool->ChangeRefCount(id, 1, 1);
    if (channel == 1) {
        windows[connection].QueueFramePrimary(id);
        return 1;
    }
    windows[connection].QueueFrameSecondary(id);
    return 1;
}
