// Candidate for 0x00A41970 CNetLayerWindow::StartAckTimer.

unsigned int FUN_0041E870();

#include "CNetLayerWindow.h"


// FUNCTION: 0x00A41970
void CNetLayerWindow::StartAckTimer()
{
    unk48 = 1;
    unk44 = FUN_0041E870() + unk38;
    if (unk44 > 0xffffdfffu)
        unk44 = 0;
}
