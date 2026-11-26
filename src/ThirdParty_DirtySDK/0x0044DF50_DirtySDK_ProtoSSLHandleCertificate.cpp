#include "DirtySDK/ProtoSSL.h"

namespace DirtySDK {

struct ProtoSSLSession {
    char pad00[0x410];
    int cert;
};

struct ProtoSSLRef {
    char pad00[0x124];
    ProtoSSLSession* session;
};

// FUNCTION: 0x0044DF50
static int ProtoSSLHandleCertificate(ProtoSSLRef* ssl, unsigned char* data) {
    ProtoSSLSession* s = ssl->session;
    int certLen = (data[3] << 16) | (data[4] << 8) | data[5];
    int chainLen = (data[0] << 16) | (data[1] << 8) | data[2];
    if (certLen > chainLen - 3) {
        return 0x1004;
    }
    int res = ProtoSSLParseCertificate(ssl, &s->cert, data + 6, certLen);
    return (res < 0) ? 0x1003 : 0x15;
}

void ProtoSSLUpdate(ProtoSSLRef* ref) {
    unsigned char buf[16];
    ProtoSSLHandleCertificate(ref, buf);
}

}
