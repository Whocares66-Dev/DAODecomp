// Candidate for 0x00A41970 CNetLayerWindow::StartAckTimer.

unsigned int FUN_0041E870();

class CNetLayerWindow {
public:
    int pad0[14];
    unsigned int unk38;
    int unk3C;
    int unk40;
    unsigned int unk44;
    int unk48;
    void StartAckTimer();
};

// FUNCTION: 0x00A41970
void CNetLayerWindow::StartAckTimer()
{
    unk48 = 1;
    unk44 = FUN_0041E870() + unk38;
    if (unk44 > 0xffffdfffu)
        unk44 = 0;
}
