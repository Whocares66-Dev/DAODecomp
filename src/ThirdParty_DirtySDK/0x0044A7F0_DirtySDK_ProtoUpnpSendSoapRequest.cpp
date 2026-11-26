#include <string.h>
#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/ProtoHttp.h"

namespace DirtySDK {

struct ProtoUpnpService {
    char serviceType[0x40];
    char scpdUrl[0x80];
    char controlUrl[0x80];
};

struct ProtoUpnpRef {
    char pad00[0x0c];
    ProtoHttpRef* http;         // 0x0c
    char pad10[0x1c];
    int serviceIdx;             // 0x2c
    char pad30[0x1b4];
    ProtoUpnpService services[4]; // 0x1e4 (each 0x140; controlUrl at +0xc0 => +0x2a4)
    int reqState;               // 0x6e4
    int bodyLen;                // 0x6e8
    int recvPos;                // 0x6ec
    char pad6f0[0x14];
    unsigned char idle;         // 0x704
    char pad705[0x44];
    char bodyBuf[0x800];        // 0x749
    char recvBuf[0x4000];       // 0xf49
};

static void ProtoUpnpResetRequest(ProtoUpnpRef* ref) {
    ref->recvPos = 0;
    ref->idle = 1;
    memset(ref->recvBuf, 0, sizeof(ref->recvBuf));
    if (ref->http != 0) {
        ProtoHttpControl(ref->http, 'keep', 0, 0, 0);
    }
}

// FUNCTION: 0x0044A7F0
static void ProtoUpnpSendSoapRequest(ProtoUpnpRef* ref) {
    if (ref->idle == 1) {
        ref->reqState = 0;
        return;
    }
    ProtoUpnpResetRequest(ref);
    ProtoHttpPost(
        ref->http,
        ref->services[ref->serviceIdx].controlUrl,
        ref->bodyBuf,
        ref->bodyLen,
        0);
}

void ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUpnpSendSoapRequest(ref);
}

}
