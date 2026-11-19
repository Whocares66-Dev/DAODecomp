#include <windows.h>

extern int DAT_00B58E00;
unsigned long FUN_0041E870();

class CNetLayerInternal {
public:
    int pad0[0xcbc / 4];
    int field_cbc;
    int pad1[2];
    unsigned short field_cc8;
    int IsSocketOpen(int kind);
};

#include <CNetLayer.h>

// FUNCTION: 0x00A33AB0
int CNetLayer::KeepHostEndpointAlive()
{
    char buf[16];
    unsigned int* local = (unsigned int*)buf;
    if (FUN_0041E870() - lastKeepAliveTick >= 3000) {
        if (joinInProgress == 0) {
            if (sessionListingMode == 1) {
                CNetLayerInternal* pi = internal;
                local[0] = pi->field_cbc;
                FindOrAddEndpoint(DAT_00B58E00, &local[0], 0, pi->field_cc8);
            } else {
                internal->IsSocketOpen(DAT_00B58E00);
            }
        }
        lastKeepAliveTick = FUN_0041E870();
    }
    return 1;
}
