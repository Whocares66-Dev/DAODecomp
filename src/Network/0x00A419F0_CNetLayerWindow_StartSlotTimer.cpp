unsigned int FUN_0041E870();

class CNetLayerWindow {
public:
    int pad0[13];
    int unk34;
    int pad1[19];
    int slotFlag[16];
    unsigned int slotDeadline[16];
    int pad2[0x20a];
    unsigned int unk92C;
    void StartSlotTimer(unsigned int slot);
};

// FUNCTION: 0x00A419F0
void CNetLayerWindow::StartSlotTimer(unsigned int slot)
{
    if (slot < unk92C) {
        slotFlag[slot] = 1;
        slotDeadline[slot] = FUN_0041E870() + unk34;
        if (slotDeadline[slot] > 0xffffdfffu)
            slotDeadline[slot] = 0;
    }
}
