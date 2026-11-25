#include <windows.h>

DWORD FUN_0041E870();

#include "CNetLayerWindow.h"


// FUNCTION: 0x00A419C0
void CNetLayerWindow::StartSendTimer()
{
    unk54 = 1;
    DWORD t = FUN_0041E870();
    unk50 = t + unk40;
    if (unk50 > 0xffffdfffu)
        unk50 = 0;
}
