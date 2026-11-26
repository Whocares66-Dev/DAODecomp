#include <string.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"

namespace DirtySDK {

extern char g_ssl3SenderClient[];
extern char g_ssl3MacPad1[];
extern char g_ssl3MacPad2[];

struct CryptMD5 {
    int pad[0x48 / 4];
    unsigned count;
    unsigned state[4];
};

struct CryptSha1 {
    unsigned int count;
    unsigned int partial;
    unsigned int state[5];
    int buf[16];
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
    char pad44[0x50];
    unsigned char masterSecret[48];
    char padc4[0x8c];
    const unsigned char* writeKey;
    CryptMD5 md5;
    CryptSha1 sha1;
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
    double data[32];
};

struct Digest20 {
    int data[5];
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

// FUNCTION: 0x0044E2D0
int ProtoSSLSendFinished(ProtoSSLRef* ssl) {
    ProtoSSLSession* s = ssl->session;
    Digest20 digestBuf;
    unsigned char* digest = (unsigned char*)&digestBuf;
    CryptMD5 md5;
    CryptSha1 sha1;
    Buffer256 outBuf;
    unsigned char* out = (unsigned char*)&outBuf;
    unsigned char hdr[4];

    md5 = s->md5;
    CryptMD5Update(&md5, g_ssl3SenderClient, 4);
    CryptMD5Update(&md5, (const char*)s->masterSecret, 48);
    CryptMD5Update(&md5, g_ssl3MacPad1, 48);
    CryptMD5Final(&md5, digest, 16);
    CryptMD5Init(&md5);
    CryptMD5Update(&md5, (const char*)s->masterSecret, 48);
    CryptMD5Update(&md5, g_ssl3MacPad2, 48);
    CryptMD5Update(&md5, (const char*)digest, 16);
    CryptMD5Final(&md5, out, 16);

    sha1 = s->sha1;
    CryptSha1Update(&sha1, g_ssl3SenderClient, 4);
    CryptSha1Update(&sha1, s->masterSecret, 48);
    CryptSha1Update(&sha1, g_ssl3MacPad1, 40);
    CryptSha1Final(&sha1, digest, 20);
    CryptSha1Init(&sha1);
    CryptSha1Update(&sha1, s->masterSecret, 48);
    CryptSha1Update(&sha1, g_ssl3MacPad2, 40);
    CryptSha1Update(&sha1, digest, 20);
    CryptSha1Final(&sha1, out + 16, 20);

    hdr[0] = 0x14;
    hdr[1] = 0;
    hdr[2] = 0;
    hdr[3] = 0x24;
    ProtoSSLBuildRecord(ssl, 0x16, hdr, 4, out, 36);
    return 0x19;
}

int ProtoSSLSendClientKeyExchange(ProtoSSLRef* ssl) {
    unsigned char tmp[4];
    ProtoSSLBuildRecord(ssl, 0x16, tmp, 4, 0, 0);
    return 0;
}

}
