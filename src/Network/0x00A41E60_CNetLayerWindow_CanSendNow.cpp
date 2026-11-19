class CNetLayerWindow {
public:
    int pad0[0x2c / 4];
    unsigned int unk2C;
    int pad1[(0x40 - 0x30) / 4];
    unsigned int unk40;
    int pad2[(0x50 - 0x44) / 4];
    unsigned int unk50;
    int unk54;
    int pad3[(0x16c - 0x58) / 4];
    int unk16C;
    int pad4[(0x928 - 0x170) / 4];
    unsigned int unk928;
    unsigned int unk92C;
    int pad5[(0x93c - 0x930) / 4];
    unsigned int unk93C;
    int CanSendNow(unsigned int now);
};

// FUNCTION: 0x00A41E60
int CNetLayerWindow::CanSendNow(unsigned int now)
{
    if (unk16C == 0 && unk2C < unk92C && unk93C == 0) {
        return 1;
    }
    unsigned int window = unk50;
    unsigned int count = unk928;
    if (count > 0x96) {
        unsigned int base = unk40;
        if (window >= (base >> 1)) {
            window = window - (base >> 1);
        }
        if (count > 0x12c) {
            if (window >= (base >> 2)) {
                window = window - (base >> 2);
            }
        }
    }
    if (unk54 == 1 && now > window) {
        return 1;
    }
    return 0;
}
