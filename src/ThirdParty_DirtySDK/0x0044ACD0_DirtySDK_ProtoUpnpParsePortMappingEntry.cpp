#include <string.h>
#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/Xml.h"

namespace DirtySDK {

struct ProtoUpnpRef {
    char pad00[0x1b4];
    unsigned int intAddr;
    int intPort;
    int unk1bc;
    unsigned char desc[0x1f];
    unsigned char enabled;
    char pad1e0[0xf49 - 0x1e0];
    char recvBuf[0x4000];
};

// FUNCTION: 0x0044ACD0
static void ProtoUpnpParsePortMappingEntry(ProtoUpnpRef* ref) {
    const char* xml = XmlFind(ref->recvBuf, "%*:Envelope.%*:Body.%*:GetSpecificPortMappingEntryResponse");
    if (xml != 0) {
        const char* sub = XmlFind(xml, ".NewInternalClient");
        if (sub != 0) {
            ref->intAddr = XmlContentGetAddress((unsigned char*)sub, 0);
        }
        sub = XmlFind(xml, ".NewInternalPort");
        if (sub != 0) {
            ref->intPort = XmlContentGetInteger((unsigned char*)sub, 0);
        }
        sub = XmlFind(xml, ".NewEnabled");
        if (sub != 0) {
            ref->enabled = (unsigned char)XmlContentGetInteger((unsigned char*)sub, 0);
        }
        memset(ref->desc, 0, sizeof(ref->desc));
        sub = XmlFind(xml, ".NewPortMappingDescription");
        if (sub != 0) {
            XmlContentGetString(sub, ref->desc, sizeof(ref->desc), (const unsigned char*)"");
        }
    }
}

void ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUpnpParsePortMappingEntry(ref);
}

}
