class CNetLayer;

extern int DAT_00B588B4;
extern int DAT_00B58DF4;

#include "CNetLayerWindow.h"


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
