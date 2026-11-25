unsigned int FUN_0041E870();

#include "CNetLayerWindow.h"


// FUNCTION: 0x00A419F0
void CNetLayerWindow::StartSlotTimer(unsigned int slot)
{
    if (slot < unk92C) {
        b84[slot] = 1;
        bc4[slot] = FUN_0041E870() + unk34;
        if (bc4[slot] > 0xffffdfffu)
            bc4[slot] = 0;
    }
}
