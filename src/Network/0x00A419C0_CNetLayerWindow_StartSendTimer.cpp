#include <windows.h>

DWORD FUN_0041E870();

class CNetLayerWindow {
public:
    int pad0[16];
    unsigned int unk40;
    int pad1[3];
    unsigned int unk50;
    unsigned int unk54;
    void StartSendTimer();
};

// FUNCTION: 0x00A419C0
void CNetLayerWindow::StartSendTimer()
{
    unk54 = 1;
    DWORD t = FUN_0041E870();
    unk50 = t + unk40;
    if (unk50 > 0xffffdfffu)
        unk50 = 0;
}
