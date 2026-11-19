// Candidate for 0x00A41A40 CNetLayerWindow::IsSlotTimerExpired.

class CNetLayerWindow {
public:
    int pad0[33];
    int slotFlag[16];
    unsigned int slotDeadline[16];
    int pad1[0x20a];
    unsigned int unk92C;
    int IsSlotTimerExpired(unsigned int slot, unsigned int now);
};

// FUNCTION: 0x00A41A40
int CNetLayerWindow::IsSlotTimerExpired(unsigned int slot, unsigned int now)
{
    if (slot < unk92C && slotFlag[slot] == 1 && now > slotDeadline[slot])
        return 1;
    return 0;
}
