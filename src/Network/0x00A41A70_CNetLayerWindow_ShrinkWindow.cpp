class CNetLayerWindow {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    int pad24[(0x64 - 0x24) / 4];
    unsigned short a64[16];
    unsigned int b84[16];
    unsigned int bc4[16];
    unsigned short d104[16];
    unsigned int e124[16];
    int pad164[(0x92c - 0x164) / 4];
    unsigned int unk92C;
    unsigned int unk930;
    unsigned int unk934;
    unsigned int unk938;
    unsigned int unk93C;
    unsigned int unk940;
    unsigned int unk944;
    void ShrinkWindow();
};

// FUNCTION: 0x00A41A70
void CNetLayerWindow::ShrinkWindow()
{
    unsigned int size = unk92C;
    if (size <= 4) {
        if (unk93C == 1) {
            unk93C = 0;
        }
        if (unk92C <= 4) {
            return;
        }
    }
    if (unk93C == 1) {
        unsigned int start = unk1C;
        unsigned int cur = start;
        unsigned int count = 0;
        while (cur != unk20) {
            cur++;
            count++;
            if (cur > 0xffff) {
                cur = 0;
            }
        }
        if (count <= (size >> 1)) {
            unsigned int i = unk1C;
            if (i != unk20) {
                do {
                    unsigned int idx = i % unk92C;
                    if (idx >= (unk92C >> 1)) {
                        a64[idx - (unk92C >> 1)] = a64[idx];
                        b84[idx - (unk92C >> 1)] = b84[idx];
                        bc4[idx - (unk92C >> 1)] = bc4[idx];
                        a64[idx] = 0;
                        b84[idx] = 0;
                        bc4[idx] = 0;
                    }
                    i++;
                    if (i > 0xffff) {
                        i = 0;
                    }
                } while (i != unk20);
            }
            unk92C = unk92C >> 1;
            unk93C = 0;
        }
    }
}


