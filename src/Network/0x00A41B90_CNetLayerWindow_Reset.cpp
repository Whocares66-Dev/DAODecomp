class CNetLayer;

extern int DAT_00B588B4;
extern int DAT_00B58DF4;

class CNetLayerWindow {
public:
    int unk0;
    CNetLayer* layer;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int pad44[(0x4c - 0x44) / 4];
    unsigned int unk4C;
    int pad50[(0x64 - 0x50) / 4];
    unsigned short a64[16];
    unsigned int b84[16];
    unsigned int bc4[16];
    unsigned short d104[16];
    unsigned int e124[16];
    int pad164[(0x924 - 0x164) / 4];
    unsigned int unk924;
    unsigned int unk928;
    unsigned int unk92C;
    unsigned int unk930;
    unsigned int unk934;
    unsigned int unk938;
    unsigned int unk93C;
    unsigned int unk940;
    unsigned int unk944;
    void StartSendTimer();
    void StartAckTimer();
    void StartIdleTimer();
    void Reset(void* netLayer);
};

// FUNCTION: 0x00A41B90
void CNetLayerWindow::Reset(void* netLayer)
{
    layer = (CNetLayer*)netLayer;
    unk8 = 0;
    unk18 = 100;
    unkC = DAT_00B588B4;
    unk10 = DAT_00B58DF4;
    unk14 = DAT_00B58DF4;
    unk20 = 0;
    unk28 = 0x10;
    unk1C = 0;
    unk2C = 0;
    unk24 = 0;
    unk30 = 1;
    unk34 = 0xdac;
    unk38 = 0x7d0;
    unk40 = 0x1f4;
    unk3C = 0xea60;
    unk940 = 0;
    unk944 = 0;
    for (int i = 0; i < 16; ++i) {
        a64[i] = 0;
        b84[i] = 0;
        bc4[i] = 0;
        d104[i] = 0;
        e124[i] = 0;
    }
    unk924 = 0;
    unk928 = 0;
    unk4C = 0;
    StartSendTimer();
    StartAckTimer();
    StartIdleTimer();
    unk934 = 0;
    unk938 = 0;
    unk93C = 0;
    unk92C = 0x10;
    unk930 = 0x10;
    unk0 = 1;
}
