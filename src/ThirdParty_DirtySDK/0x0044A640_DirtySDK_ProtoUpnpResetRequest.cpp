#include <string.h>
#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/ProtoHttp.h"

namespace DirtySDK {

struct ProtoUpnpRef {
    char pad00[0x0c];
    ProtoHttpRef* http;     // 0x0c
    char pad10[0x6dc];
    int recvPos;            // 0x6ec
    char pad6f0[0x14];
    unsigned char idle;     // 0x704
    char pad705[0x844];
    char recvBuf[0x4000];   // 0xf49
};

// FUNCTION: 0x0044A640
static void ProtoUpnpResetRequest(ProtoUpnpRef* ref) {
    ref->recvPos = 0;
    ref->idle = 1;
    memset(ref->recvBuf, 0, sizeof(ref->recvBuf));
    if (ref->http != 0) {
        ProtoHttpControl(ref->http, 'keep', 0, 0, 0);
    }
}

void ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUpnpResetRequest(ref);
}

}
