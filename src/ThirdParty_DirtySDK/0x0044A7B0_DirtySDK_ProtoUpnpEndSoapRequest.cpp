#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/Util.h"

namespace DirtySDK {

struct ProtoUpnpRef {
    char pad00[0x6e8];
    int bodyLen;
    char pad6ec[0x1d];
    char actionName[0x40];
    char bodyBuf[0x800];
};

// FUNCTION: 0x0044A7B0
static void ProtoUpnpEndSoapRequest(ProtoUpnpRef* ref) {
    char* buf = ref->bodyBuf + ref->bodyLen;
    int len = sizeof(ref->bodyBuf) - ref->bodyLen;
    ref->bodyLen += ds_snzprintf(
        buf,
        len,
        "  </u:%s>\r\n </s:Body>\r\n</s:Envelope>\r\n\r\n",
        ref->actionName);
}

void ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUpnpEndSoapRequest(ref);
}

}
