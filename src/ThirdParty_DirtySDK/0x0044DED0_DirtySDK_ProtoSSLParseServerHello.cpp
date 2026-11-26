#include <string.h>
#include "DirtySDK/ProtoSSL.h"

namespace DirtySDK {

struct ProtoSSLCipherSuite {
    unsigned char idHi;
    unsigned char idLo;
    unsigned char unk2;
    unsigned char cipher;
    unsigned char mac;
};

extern ProtoSSLCipherSuite g_sslCipherSuites[2];

struct ProtoSSLSession {
    char pad00[0x20];
    ProtoSSLCipherSuite* suite;
    char pad24[0x20];
    unsigned char serverRandom[32];
};

struct ProtoSSLRef {
    char pad00[0x124];
    ProtoSSLSession* session;
};

// FUNCTION: 0x0044DED0
static int ProtoSSLParseServerHello(ProtoSSLRef* ssl, const unsigned char* data) {
    ProtoSSLSession* s = ssl->session;
    if (data[0] != 3 || data[1] != 0) {
        return 0x1004;
    }
    data += 2;
    memcpy(s->serverRandom, data, sizeof(s->serverRandom));
    data += 32;
    data += data[0] + 1;
    s->suite = 0;
    for (int i = 0; i < 2; ++i) {
        if (data[0] == g_sslCipherSuites[i].idHi && data[1] == g_sslCipherSuites[i].idLo) {
            s->suite = &g_sslCipherSuites[i];
            break;
        }
    }
    return 0x15;
}

void ProtoSSLUpdate(ProtoSSLRef* ref) {
    unsigned char buf[64];
    ProtoSSLParseServerHello(ref, buf);
}

}
