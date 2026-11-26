#include <string.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"
#include "DirtySDK/Socket.h"

namespace DirtySDK {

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
    int pad00;                      // 0x000
    int writeSeq;                   // 0x004
    int sendOff;                    // 0x008
    int sendLen;                    // 0x00c
    int readSeq;                    // 0x010
    int recvLen;                    // 0x014
    int recvOff;                    // 0x018
    int pad1c;                      // 0x01c
    ProtoSSLSuite* suite;           // 0x020
    unsigned char clientRandom[32]; // 0x024
    char pad44[0x50];               // 0x044
    unsigned char masterSecret[48]; // 0x094
    char padc4[0x84];               // 0x0c4
    const unsigned char* writeKey;  // 0x148
    char pad14c[8];                 // 0x14c
    CryptMD5 md5;                   // 0x154
    CryptSha1 sha1;                 // 0x1b0
    CryptArc4 readCipher;           // 0x20c
    CryptArc4 writeCipher;          // 0x30e
    char pad410[0x958 - 0x410];     // 0x410
    unsigned char buffer[0x4000];   // 0x958
};

struct ProtoSSLRef {
    SocketRec* socket;              // 0x000
    char pad04[0x118];
    int state;                      // 0x11c
    int pad120;
    ProtoSSLSession* session;       // 0x124
};

struct MacHeader {
    unsigned char seq0, seq1, seq2, seq3, seq4, seq5, seq6, seq7;
    unsigned char type;
    unsigned char lenHi;
    unsigned char lenLo;
};

struct Digest20 {
    int data[5];
};

union HashCtx {
    CryptMD5 md5;
    CryptSha1 sha1;
};

static int ProtoSSLBuildRecord(ProtoSSLRef* ssl, int type, const unsigned char* hdr, int hdrLen, const unsigned char* payload, int payloadLen) {
    ProtoSSLSession* s = ssl->session;
    unsigned char* dst = s->buffer + 5;
    s->buffer[0] = (unsigned char)type;
    s->buffer[1] = 3;
    s->buffer[2] = 0;
    memcpy(dst, hdr, hdrLen);
    memcpy(dst + hdrLen, payload, payloadLen);
    int total = hdrLen + payloadLen;
    if ((unsigned char)type == 0x16) {
        CryptMD5Update(&s->md5, (const char*)dst, total);
        CryptSha1Update(&s->sha1, dst, total);
    }
    if (ssl->state >= 0x18 && ssl->state <= 0x1e && s->suite != 0) {
        MacHeader macHdr;
        Digest20 digest;
        HashCtx ctx;
        unsigned char* seq = (unsigned char*)&s->writeSeq;
        macHdr.seq0 = 0;
        macHdr.seq1 = 0;
        macHdr.seq2 = 0;
        macHdr.seq3 = 0;
        macHdr.seq4 = seq[3];
        macHdr.seq5 = seq[2];
        macHdr.seq6 = seq[1];
        macHdr.seq7 = seq[0];
        macHdr.type = s->buffer[0];
        macHdr.lenHi = (unsigned char)(total >> 8);
        macHdr.lenLo = (unsigned char)total;
        if (s->suite->mac == 16) {
            CryptMD5Init(&ctx.md5);
            CryptMD5Update(&ctx.md5, (const char*)s->writeKey, 16);
            CryptMD5Update(&ctx.md5, g_ssl3MacPad1, 48);
            CryptMD5Update(&ctx.md5, (const char*)&macHdr, 11);
            CryptMD5Update(&ctx.md5, (const char*)dst, total);
            CryptMD5Final(&ctx.md5, (unsigned char*)&digest, 16);
            CryptMD5Init(&ctx.md5);
            CryptMD5Update(&ctx.md5, (const char*)s->writeKey, 16);
            CryptMD5Update(&ctx.md5, g_ssl3MacPad2, 48);
            CryptMD5Update(&ctx.md5, (const char*)&digest, 16);
            CryptMD5Final(&ctx.md5, dst + total, 16);
            total += 16;
        }
        if (s->suite->mac == 20) {
            CryptSha1Init(&ctx.sha1);
            CryptSha1Update(&ctx.sha1, s->writeKey, 20);
            CryptSha1Update(&ctx.sha1, g_ssl3MacPad1, 40);
            CryptSha1Update(&ctx.sha1, &macHdr, 11);
            CryptSha1Update(&ctx.sha1, dst, total);
            CryptSha1Final(&ctx.sha1, (unsigned char*)&digest, 20);
            CryptSha1Init(&ctx.sha1);
            CryptSha1Update(&ctx.sha1, s->writeKey, 20);
            CryptSha1Update(&ctx.sha1, g_ssl3MacPad2, 40);
            CryptSha1Update(&ctx.sha1, &digest, 20);
            CryptSha1Final(&ctx.sha1, dst + total, 20);
            total += 20;
        }
        if (s->suite->cipher == 1) {
            CryptArc4Apply(&s->writeCipher, dst, total);
        }
    }
    s->writeSeq += 1;
    s->buffer[3] = (unsigned char)(total >> 8);
    s->buffer[4] = (unsigned char)total;
    s->sendLen = total + 5;
    s->sendOff = 0;
    return 0;
}

int ProtoSSLSendClientKeyExchange(ProtoSSLRef* ssl) {
    unsigned char tmp[4];
    ProtoSSLBuildRecord(ssl, 0x16, tmp, 4, 0, 0);
    return 0;
}

// FUNCTION: 0x0044EB60
int ProtoSSLSend(ProtoSSLRef* ref, const char* data, int len) {
    int result = -1;
    int* pState = &ref->state;

    if (len < 0) {
        len = (int)strlen(data);
    }

    if (*pState == 0x1e) {
        result = 0;
        if (ref->session->sendLen == 0) {
            if (len > 16000) {
                len = 16000;
            }
            ProtoSSLBuildRecord(ref, 0x17, 0, 0, (const unsigned char*)data, len);
            result = len;
            ProtoSSLUpdate(ref);
        }
    }

    if (*pState == 0x1f) {
        SocketRec* sock = ref->socket;
        return SocketSendto(sock, data, len, 0, 0, 0);
    }

    return result;
}

}
