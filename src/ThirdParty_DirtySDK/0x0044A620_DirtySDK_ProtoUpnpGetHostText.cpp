#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/Socket.h"

namespace DirtySDK {

struct ProtoUpnpRef {
    char pad00[0x6f0];
    unsigned int hostAddr;
};

// FUNCTION: 0x0044A620
static const char* ProtoUpnpGetHostText(ProtoUpnpRef* ref) {
    unsigned int addr = ref->hostAddr;
    if (addr != (unsigned int)-1 && addr != 0) {
        return SocketInAddrGetText(addr);
    }
    return "";
}

int ProtoUpnpControl(ProtoUpnpRef* ref, int select, int value, int value2, void* ptr) {
    *(const char**)ptr = ProtoUpnpGetHostText(ref);
    return 0;
}

}
