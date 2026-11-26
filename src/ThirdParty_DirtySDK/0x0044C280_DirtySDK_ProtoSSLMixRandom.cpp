#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"
#include "DirtySDK/Net.h"

namespace DirtySDK {

extern unsigned int DAT_00c1e740[4];

// FUNCTION: 0x0044C280
static void ProtoSSLMixRandom(unsigned char* buf, CryptArc4* state, int len) {
    int i;
    if (DAT_00c1e740[0] == 0) {
        DAT_00c1e740[0] = NetTick();
    }
    DAT_00c1e740[1] += NetTick();
    DAT_00c1e740[2] += 1;
    for (i = 0; i < 32; ++i) {
        DAT_00c1e740[3] += ((unsigned int*)&i)[i];
    }
    if (buf != 0) {
        CryptArc4Init(state, (const unsigned char*)DAT_00c1e740, 16, 3);
        CryptArc4Apply(state, buf, len);
    }
}

int ProtoSSLRecv(ProtoSSLRef* ref, char* buffer, int length) {
    ProtoSSLMixRandom((unsigned char*)buffer, (CryptArc4*)ref, length);
    return 0;
}

}
