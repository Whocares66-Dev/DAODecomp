#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/Xml.h"

namespace DirtySDK {

struct ProtoUpnpRef {
    char pad00[0x0c];
    ProtoHttpRef* http;     // 0x0c
    char pad10[0x6d4];
    int reqState;           // 0x6e4
    int bodyLen;            // 0x6e8
    int lastError;          // 0x6ec
    char pad6f0[0x14];
    unsigned char idle;     // 0x704
    char pad705[0x844];
    char recvBuf[0x4000];   // 0xf49
};

static int ProtoUpnpPollResponse(ProtoUpnpRef* ref) {
    ProtoHttpUpdate(ref->http);
    int res = ProtoHttpRecvAll(ref->http, ref->recvBuf, sizeof(ref->recvBuf));
    if (res > 0) {
        ref->idle = 0;
        ref->reqState = 0;
        return 1;
    }
    if (res < 0) {
        ref->idle = 0;
        ref->reqState = 0;
        return -1;
    }
    return 0;
}

// FUNCTION: 0x0044A840
static int ProtoUpnpCheckResponse(ProtoUpnpRef* ref) {
    int res = ProtoUpnpPollResponse(ref);
    if (res == 0) {
        return 0;
    }
    int code = ProtoHttpStatus(ref->http, 'code', 0, 0);
    if (code != 200) {
        if (code == 500) {
            const char* xml = XmlFind(ref->recvBuf, "%*:Envelope.%*:Body.%*:Fault.detail.UPnPError");
            if (xml != 0) {
                xml = XmlFind(xml, ".errorCode");
                if (xml != 0) {
                    ref->lastError = XmlContentGetInteger((unsigned char*)xml, 0);
                }
            }
        }
        res = -1;
    }
    return res;
}

void ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUpnpCheckResponse(ref);
}

}
