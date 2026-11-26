#include <string.h>
#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/ProtoUdp.h"
#include "DirtySDK/Util.h"

namespace DirtySDK {

struct ProtoUpnpRef {
    int refs;                       // +0x000
    int memGroup;                   // +0x004
    ProtoUdpRef* udp;               // +0x008
    ProtoHttpRef* http;             // +0x00C
    unsigned int localAddr;         // +0x010
    unsigned int lastTick;          // +0x014
    char multicastAddr[16];         // +0x018
    unsigned int status;            // +0x028
    int serviceIdx;                 // +0x02C
    char statusText[0x80];          // +0x030
    char urlBase[0x40];             // +0x0B0
    char padF0[0xBF];               // +0x0F0
    unsigned char found;            // +0x1AF
    char pad1B0[0x6E4 - 0x1B0];     // +0x1B0
    int reqState;                   // +0x6E4
    char pad6E8[0xF49 - 0x6E8];     // +0x6E8
    char recvBuf[0x4000];           // +0xF49
};

// FUNCTION: 0x0044A500
static int ProtoUpnpParseSsdpResponse(ProtoUpnpRef* ref, char* buf) {
    unsigned int locTag[3];
    strcpy((char*)locTag, "Location:");
    if (strncmp(buf, "HTTP", 4) != 0) {
        return 0;
    }
    if (ds_stristr((unsigned char*)buf, (unsigned char*)"urn:schemas-upnp-org:device:wanconnectiondevice") == 0) {
        return 0;
    }
    char* loc = (char*)ds_stristr((unsigned char*)buf, (unsigned char*)locTag);
    if (loc == 0) {
        return 0;
    }
    char* p = loc + 9;
    while (*p != 0 && *p <= ' ') {
        p++;
    }
    int i = 0;
    while (i < 0x7f && *p != 0 && *p != '\r' && *p != '\n') {
        ref->statusText[i++] = *p++;
    }
    ref->statusText[i] = 0;
    char* http = (char*)ds_stristr((unsigned char*)ref->statusText, (unsigned char*)"http");
    if (http != 0) {
        char* slash = (char*)ds_stristr((unsigned char*)http, (unsigned char*)"//");
        if (slash != 0) {
            char* end = strchr(slash + 2, '/');
            if (end != 0) {
                ds_strsubzcpy(ref->urlBase, 0x40, ref->statusText, (int)(end - ref->statusText));
            }
        }
    }
    ref->found = 1;
    ref->reqState = 0;
    return 1;
}

void __cdecl ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    int res = ProtoUdpRecv(ref->udp, ref->recvBuf, 0x400, 0);
    if (res > 0) {
        ref->recvBuf[res] = 0;
        ProtoUpnpParseSsdpResponse(ref, ref->recvBuf);
        ref->status |= 1;
    }
}

}
