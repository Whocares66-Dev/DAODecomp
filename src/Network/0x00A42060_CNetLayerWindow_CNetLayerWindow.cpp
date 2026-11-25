// The verified header omits the queue destructor used for constructor unwinding.
// Supply its declaration locally until the shared header declares it.
#define PopFront() PopFront(); ~CNetLayerIdQueue()
#include "CNetLayerIdQueue.h"
#undef PopFront

#include "CNetLayerWindow.h"


// FUNCTION: 0x00A42060
CNetLayerWindow::CNetLayerWindow()
    : primaryQueue(0), secondaryQueue(0), unk184(0), unk194(0)
{
    deflStream = 0;
    inflStream = 0;
    unk0 = 1;
    Reset(0);
}
