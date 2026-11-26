#include "DirtySDK/Crypt.h"

namespace DirtySDK {
struct NetConn { int unk0; int state; void* upnp; };
extern NetConn* g_netConn;
void ProtoUpnpControl(void* upnp, unsigned int a, unsigned int b, int c, int d);

namespace DirtySDK {

// From src/ThirdParty_DirtySDK/0x00444DE0_DirtySDK_NetConnConnect.cpp
// FUNCTION: 0x00444DE0
unsigned int NetConnConnect() {
    NetConn* conn = g_netConn;
    if (conn->state == 0) {
        conn->state = 1;
        if (conn->upnp != 0)
            ProtoUpnpControl(conn->upnp, 0x6d616372, 0x64736367, 0, 0);
    }
    return 0;
}
}

// From src/ThirdParty_DirtySDK/0x004511F0_DirtySDK_CryptBigFromBytes.cpp
// FUNCTION: 0x004511F0
static int CryptBigFromBytes(const unsigned char* src, unsigned short* dst, int wanted, int count) {
    int fullWords = count / 2;
    int words = (count + 1) / 2;
    if (wanted < 0) {
        wanted = words;
    } else if (wanted > words) {
        while (wanted > words) {
            *dst++ = 0;
            --wanted;
        }
    }
    if (fullWords != words) {
        *dst++ = *src++;
        --wanted;
    }
    while (wanted > 0) {
        *dst++ = (unsigned short)((src[0] << 8) | src[1]);
        src += 2;
        --wanted;
    }
    return words;
}

void CryptBigModExp(void* result, void* base, int exponentSize, int modulusSize) {
    CryptBigFromBytes((const unsigned char*)base, (unsigned short*)result, modulusSize, exponentSize);
}

}
