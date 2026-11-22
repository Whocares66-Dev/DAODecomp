// The verified header omits the queue destructor used for constructor unwinding.
// Supply its declaration locally until the shared header declares it.
#define PopFront() PopFront(); ~CNetLayerIdQueue()
#include "CNetLayerIdQueue.h"
#undef PopFront

class CNetLayerWindow {
public:
    int unk0;
    int pad4[0x58];
    CNetLayerIdQueue primaryQueue;
    CNetLayerIdQueue secondaryQueue;
    CNetLayerIdQueue unk184;
    CNetLayerIdQueue unk194;
    int pad1A4[(0x948 - 0x1a4) / 4];
    unsigned int unk948;
    unsigned int unk94c;
    CNetLayerWindow();
    void Reset(void* netLayer);
};

// FUNCTION: 0x00A42060
CNetLayerWindow::CNetLayerWindow()
    : primaryQueue(0), secondaryQueue(0), unk184(0), unk194(0)
{
    unk948 = 0;
    unk94c = 0;
    unk0 = 1;
    Reset(0);
}
