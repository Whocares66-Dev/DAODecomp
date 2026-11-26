#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/Util.h"

namespace DirtySDK {

struct ProtoUpnpRef {
    char pad00[0x6e8];
    int bodyLen;
    char pad6ec[0x5d];
    char bodyBuf[0x800];
};

// FUNCTION: 0x0044A770
static void ProtoUpnpAddSoapArgument(const char* value, ProtoUpnpRef* ref, const char* name) {
    char* buf = ref->bodyBuf + ref->bodyLen;
    int len = sizeof(ref->bodyBuf) - ref->bodyLen;
    ref->bodyLen += ds_snzprintf(
        buf,
        len,
        "   <%s>%s</%s>\r\n",
        name, value, name);
}

void ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUpnpAddSoapArgument("", ref, "NewRemoteHost");
    ProtoUpnpAddSoapArgument("0", ref, "NewExternalPort");
}

}
