#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/Xml.h"

namespace DirtySDK {

struct ProtoUpnpRef {
    char pad00[0x1b0];
    unsigned int extAddr;
    char pad1b4[0xd95];
    char recvBuf[0x4000];
};

// FUNCTION: 0x0044AC60
static int ProtoUpnpParseExternalAddress(ProtoUpnpRef* ref) {
    const char* xml = XmlFind(ref->recvBuf, "%*:Envelope.%*:Body.%*:GetExternalIPAddressResponse");
    if (xml != 0) {
        ref->extAddr = XmlContentGetAddress((unsigned char*)xml, 0);
        if (ref->extAddr == 0) {
            const char* sub = XmlFind(xml, ".NewExternalIPAddress");
            if (sub != 0) {
                ref->extAddr = XmlContentGetAddress((unsigned char*)sub, 0);
            }
        }
    }
    return (ref->extAddr != 0) ? 0 : -1;
}

int ProtoUpnpControl(ProtoUpnpRef* ref, int select, int value, int value2, void* ptr) {
    return ProtoUpnpParseExternalAddress(ref);
}

}
