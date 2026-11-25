// Candidate for 0x00A419A0 CNetLayerWindow::IsAckTimerExpired.

#include "CNetLayerWindow.h"


// FUNCTION: 0x00A419A0
int CNetLayerWindow::IsAckTimerExpired(unsigned int now)
{
    int r = 1;
    if (unk48 != 1 || now <= unk44)
        r = 0;
    return r;
}
