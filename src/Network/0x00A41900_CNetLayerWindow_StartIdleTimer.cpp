// Candidate for 0x00A41900 CNetLayerWindow::StartIdleTimer.

unsigned int FUN_0041E870();

class CNetLayerWindow {
public:
    int pad0[14];
    unsigned int unk38;
    unsigned int unk3C;
    int pad1[6];
    unsigned int unk58;
    unsigned int unk5C;
    int unk60;
    void StartIdleTimer();
};

// FUNCTION: 0x00A41900
void CNetLayerWindow::StartIdleTimer()
{
    unk60 = 1;
    unsigned int now = FUN_0041E870();
    unk58 = now;
    unsigned __int64 sum = (unsigned __int64)unk3C + (unsigned __int64)now;
    unsigned int hi = (unsigned int)(sum >> 32);
    unsigned int lo = (unsigned int)sum;
    if (hi != 0) {
        unk5C = 0xffffffffu;
    } else if (lo > 0xffffdfffu) {
        unk5C = 0xffffffffu;
    } else {
        unk5C = unk3C + now;
    }
}
