#include "DirtySDK/ProtoSSL.h"

namespace DirtySDK {

struct ProtoSSLSession {
    char pad00[0x18];
    int length;
    int offset;
    char pad20[0x4938];
    unsigned char buffer[0x4000];
};

struct ProtoSSLRef {
    char pad00[0x124];
    ProtoSSLSession* session;
};

// FUNCTION: 0x0044CB80
static unsigned char* ProtoSSLFindHandshakeMessage(ProtoSSLRef* ssl, unsigned char type) {
    ProtoSSLSession* s = ssl->session;
    unsigned char* p = s->buffer + s->offset;
    if (p[0] != type) {
        return 0;
    }
    int len = (p[1] << 16) | (p[2] << 8) | p[3];
    if (s->offset + len + 4 > s->length) {
        return 0;
    }
    s->offset += len + 4;
    return p + 4;
}

void ProtoSSLUpdate(ProtoSSLRef* ref) {
    ProtoSSLFindHandshakeMessage(ref, 2);
    ProtoSSLFindHandshakeMessage(ref, 11);
}

}
