// Candidate for 0x00A41A40 CNetLayerWindow::IsSlotTimerExpired.

#include "CNetLayerWindow.h"


// FUNCTION: 0x00A41A40
int CNetLayerWindow::IsSlotTimerExpired(unsigned int slot, unsigned int now)
{
    if (slot < unk92C && b84[slot] == 1 && now > bc4[slot])
        return 1;
    return 0;
}
