#include <string.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"

namespace DirtySDK {

unsigned int __cdecl NetTick();

extern unsigned int DAT_00c1e740;
extern unsigned int DAT_00c1e744;
extern unsigned int DAT_00c1e748;
extern unsigned int DAT_00c1e74c;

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
    unsigned char clientRandom[32];
    char pad44[0x10c];
    const unsigned char* writeKey;
    char pad154[0xb8];
    CryptArc4 randState;
    CryptArc4 writeCipher;
    unsigned char buffer[0x4000];
};

struct ProtoSSLRef {
    char pad00[0x11c];
    int state;
    int pad120;
    ProtoSSLSession* session;
};

struct Buffer256 {
    int data[64];
};

static void ProtoSSLMixRandom(unsigned char* out, int len, CryptArc4* arc4) {
    if (DAT_00c1e740 == 0) {
        DAT_00c1e740 = NetTick();
    }
    DAT_00c1e744 += NetTick();
    DAT_00c1e748 += 1;
    int i;
    for (i = 0; i < 32; ++i) {
        DAT_00c1e74c += (&i)[i];
    }
    if (out != 0) {
        CryptArc4Init(arc4, (const unsigned char*)&DAT_00c1e740, 16, 3);
        CryptArc4Apply(arc4, out, len);
    }
}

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

// FUNCTION: 0x0044DE20
int ProtoSSLSendClientHello(ProtoSSLRef* ssl) {
    Buffer256 bufStorage;
    unsigned char* buf = (unsigned char*)&bufStorage;
    unsigned char hdr[4];
    ProtoSSLSession* s = ssl->session;
    unsigned char* p = buf;

    *p++ = 3;
    *p++ = 0;
    ProtoSSLMixRandom(s->clientRandom, 32, &s->randState);
    memcpy(p, s->clientRandom, 32);
    p += 32;
    *p++ = 0;
    *p++ = 0;
    *p++ = 4;
    *p++ = 0;
    *p++ = 5;
    *p++ = 0;
    *p++ = 4;
    *p++ = 1;
    *p++ = 0;

    hdr[0] = 1;
    hdr[1] = 0;
    hdr[2] = 0;
    hdr[3] = (unsigned char)(p - buf);

    ProtoSSLBuildRecord(ssl, 0x16, hdr, 4, buf, (int)(p - buf));
    return 0x15;
}

int ProtoSSLSendClientKeyExchange(ProtoSSLRef* ssl) {
    ProtoSSLSession* s = ssl->session;
    unsigned char tmp[4];
    ProtoSSLMixRandom(tmp, 4, &s->randState);
    ProtoSSLBuildRecord(ssl, 0x16, tmp, 4, 0, 0);
    return 0;
}

}
