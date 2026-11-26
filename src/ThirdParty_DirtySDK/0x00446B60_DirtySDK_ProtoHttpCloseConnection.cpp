#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/ProtoSSL.h"

namespace DirtySDK {

struct ProtoHttpRef {
    ProtoSSLRef* ssl;
    char pad04[0xd67];
    unsigned char keepAlive;
};

// FUNCTION: 0x00446B60
static void ProtoHttpCloseConnection(ProtoHttpRef* ref) {
    if (ProtoSSLStat(ref->ssl, 0x73746174, 0, 0) >= 0) {
        ProtoSSLDisconnect(ref->ssl);
        ref->keepAlive = 0;
    }
}

void ProtoHttpAbort(ProtoHttpRef* ref) {
    ProtoHttpCloseConnection(ref);
}

}
