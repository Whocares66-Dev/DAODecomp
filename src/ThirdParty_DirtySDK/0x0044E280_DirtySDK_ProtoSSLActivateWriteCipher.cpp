#include <string.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"

namespace DirtySDK {

struct CryptMD5 {
    int pad[0x48 / 4];
    unsigned count;
    unsigned state[4];
};

struct CryptArc4 {
    unsigned char state[256];
    unsigned char walk;
    unsigned char swap;
};

struct ProtoSSLSuite {
    char pad[3];
    unsigned char cipher;
    unsigned char mac;
};

struct ProtoSSLSession {
    int pad00;
    int writeSeq;
    int sendLen;
    int sendOff;
    int readSeq;
    int recvLen;
    int recvOff;
    int pad1c;
    ProtoSSLSuite* suite;
    char pad24[0x12c];
    const unsigned char* writeKey;
    char pad154[0x1ba];
    CryptArc4 writeCipher;
    unsigned char buffer[0x4000];
};

struct ProtoSSLRef {
    char pad00[0x11c];
    int state;
    int pad120;
    ProtoSSLSession* session;
};

static int ProtoSSLBuildRecord(ProtoSSLRef* ssl, int type, const unsigned char* data, int dataLen, const unsigned char* data2, int data2Len) {
    if (dataLen > 0x4000) {
        dataLen = 0x4000;
    }
    ProtoSSLSession* s = ssl->session;
    int total = dataLen + data2Len;
    unsigned char* dst = s->buffer;
    if ((1 << (type & 31)) & 0x00f00000) {
        memset(dst, 0, 32);
    }
    dst[0] = (unsigned char)type;
    dst[1] = 3;
    dst[2] = 0;
    dst[3] = (unsigned char)(total >> 8);
    dst[4] = (unsigned char)total;
    if (data != 0 && dataLen > 0) {
        memcpy(dst + 5, data, dataLen);
    }
    if (data2Len > 0) {
        memcpy(dst + 5 + dataLen, data2, data2Len);
    }
    if (ssl->state >= 0x18 && s->suite != 0) {
        CryptMD5 md5;
        CryptMD5Init(&md5);
        CryptMD5Update(&md5, (const char*)&type, 1);
        CryptMD5Update(&md5, (const char*)dst + 5, total);
        CryptMD5Final(&md5, dst + 5 + total, 16);
        CryptArc4Apply(&s->writeCipher, dst + 5, total + 16);
        total += 16;
    }
    s->sendLen = total + 5;
    s->writeSeq++;
    return total;
}

// FUNCTION: 0x0044E280
static int ProtoSSLActivateWriteCipher(ProtoSSLRef* ssl) {
    ProtoSSLSession* s = ssl->session;
    CryptArc4Init(&s->writeCipher, s->writeKey, 16, 1);
    unsigned char changeCipher[4];
    changeCipher[0] = 1;
    ProtoSSLBuildRecord(ssl, 0x14, changeCipher, 1, 0, 0);
    s->writeSeq = 0;
    return 0x18;
}

void ProtoSSLUpdate(ProtoSSLRef* ref) {
    ProtoSSLActivateWriteCipher(ref);
}

}
