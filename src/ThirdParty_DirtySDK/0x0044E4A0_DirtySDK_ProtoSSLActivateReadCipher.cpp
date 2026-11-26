#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"

namespace DirtySDK {

struct CryptArc4 {
    unsigned char state[256];
    int i;
    int j;
};

struct ProtoSSLSession {
    char pad00[0x10];
    int readSeq;
    char pad14[0x138];
    const unsigned char* readKey;
    char pad150[0xbc];
    CryptArc4 readCipher;
};

struct ProtoSSLRef {
    char pad00[0x124];
    ProtoSSLSession* session;
};

// FUNCTION: 0x0044E4A0
static int ProtoSSLActivateReadCipher(ProtoSSLRef* ssl) {
    ProtoSSLSession* s = ssl->session;
    CryptArc4Init(&s->readCipher, s->readKey, 16, 1);
    s->readSeq = 0;
    return 0x1a;
}

void ProtoSSLUpdate(ProtoSSLRef* ref) {
    ProtoSSLActivateReadCipher(ref);
}

}
