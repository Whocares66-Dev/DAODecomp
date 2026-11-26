#include "DirtySDK/ProtoUpnp.h"

namespace DirtySDK {

struct ProtoUdpRef;

int __cdecl ProtoUdpOpen(ProtoUdpRef* ref, int port);
int __cdecl ProtoUdpSend(ProtoUdpRef* ref, const void* data, int length, const void* addr);

struct ProtoUpnpRef {
    char pad00[0x08];
    ProtoUdpRef* udp;       // 0x08
    char pad0c[0x0c];
    char multicastAddr[16]; // 0x18
    char pad28[0x6e0];
    unsigned char udpOpen;  // 0x708
};

// FUNCTION: 0x0044A4C0
static void ProtoUpnpSendSsdpSearch(ProtoUpnpRef* ref) {
    if (ref->udpOpen == 0) {
        if (ProtoUdpOpen(ref->udp, 0) == 0) {
            ref->udpOpen = 1;
        }
    }
    ProtoUdpSend(
        ref->udp,
        "M-SEARCH * HTTP/1.1\r\n"
        "Host:239.255.255.250:1900\r\n"
        "ST:urn:schemas-upnp-org:device:WANConnectionDevice:1\r\n"
        "Man:\"ssdp:discover\"\r\n"
        "MX:3\r\n\r\n",
        0x84,
        ref->multicastAddr);
}

void ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUpnpSendSsdpSearch(ref);
}

}
