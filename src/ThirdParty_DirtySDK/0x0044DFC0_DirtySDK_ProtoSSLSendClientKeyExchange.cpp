#include <string.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"
#include "DirtySDK/Net.h"

namespace DirtySDK {

extern unsigned int DAT_00c1e740[4];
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

struct CryptRSA {
    int modLen;                 // +0x000
    int expLen;                 // +0x004
    int data[0x400 / 4];        // +0x008
    int mod[0x104 / 4];         // +0x408
    int exp[0x108 / 4];         // +0x50C (total 0x614)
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
    unsigned char serverRandom[32]; // 0x044
    unsigned char preMaster[48];    // 0x064
    unsigned char masterSecret[48]; // 0x094
    unsigned char keyBlock[128];    // 0x0c4
    unsigned char* readMac;         // 0x144
    unsigned char* writeMac;        // 0x148
    unsigned char* readKey;         // 0x14c
    unsigned char* writeKey;        // 0x150
    CryptMD5 md5;                   // 0x154
    CryptSha1 sha1;                 // 0x1b0
    CryptArc4 readCipher;           // 0x20c
    CryptArc4 writeCipher;          // 0x30e
    char pad410[0x438];             // 0x410
    int keyModSize;                 // 0x848
    unsigned char keyModData[0x84]; // 0x84c
    int keyExpSize;                 // 0x8d0
    unsigned char keyExpData[0x84]; // 0x8d4
    unsigned char buffer[0x4000];   // 0x958
};

struct ProtoSSLRef {
    char pad00[0x11c];
    int state;
    int pad120;
    ProtoSSLSession* session;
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

struct Buf256 {
    int data[64];
};

union HashCtx {
    CryptMD5 md5;
    CryptSha1 sha1;
};

static void ProtoSSLMixRandom(unsigned char* buf, int len, CryptArc4* state) {
    int i;
    if (DAT_00c1e740[0] == 0) {
        DAT_00c1e740[0] = NetTick();
    }
    DAT_00c1e740[1] += NetTick();
    DAT_00c1e740[2] += 1;
    for (i = 0; i < 32; ++i) {
        DAT_00c1e740[3] += ((unsigned int*)&i)[i];
    }
    if (buf != 0) {
        CryptArc4Init(state, (const unsigned char*)DAT_00c1e740, 16, 3);
        CryptArc4Apply(state, buf, len);
    }
}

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
            CryptMD5Update(&ctx.md5, (const char*)s->writeMac, 16);
            CryptMD5Update(&ctx.md5, g_ssl3MacPad1, 48);
            CryptMD5Update(&ctx.md5, (const char*)&macHdr, 11);
            CryptMD5Update(&ctx.md5, (const char*)dst, total);
            CryptMD5Final(&ctx.md5, (unsigned char*)&digest, 16);
            CryptMD5Init(&ctx.md5);
            CryptMD5Update(&ctx.md5, (const char*)s->writeMac, 16);
            CryptMD5Update(&ctx.md5, g_ssl3MacPad2, 48);
            CryptMD5Update(&ctx.md5, (const char*)&digest, 16);
            CryptMD5Final(&ctx.md5, dst + total, 16);
            total += 16;
        }
        if (s->suite->mac == 20) {
            CryptSha1Init(&ctx.sha1);
            CryptSha1Update(&ctx.sha1, s->writeMac, 20);
            CryptSha1Update(&ctx.sha1, g_ssl3MacPad1, 40);
            CryptSha1Update(&ctx.sha1, &macHdr, 11);
            CryptSha1Update(&ctx.sha1, dst, total);
            CryptSha1Final(&ctx.sha1, (unsigned char*)&digest, 20);
            CryptSha1Init(&ctx.sha1);
            CryptSha1Update(&ctx.sha1, s->writeMac, 20);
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

// FUNCTION: 0x0044DFC0
int __cdecl ProtoSSLSendClientKeyExchange(ProtoSSLRef* ssl) {
    ProtoSSLSession* s = ssl->session;
    CryptRSA rsa;
    Buf256 tmpBuf;
    unsigned char* tmp = (unsigned char*)&tmpBuf;
    CryptMD5 md5;
    CryptSha1 sha1;
    unsigned char hdr[4];
    int i;

    ProtoSSLMixRandom(s->preMaster, sizeof(s->preMaster), &s->readCipher);
    s->preMaster[0] = 3;
    s->preMaster[1] = 0;

    CryptRSAInit(&rsa, s->keyModData, s->keyModSize, s->keyExpData, s->keyExpSize);
    CryptRSAInitMaster(&rsa, s->preMaster, sizeof(s->preMaster));
    CryptRSAEncrypt(&rsa);

    for (i = 0; i < 3; ++i) {
        CryptMD5Init(&md5);
        CryptMD5Update(&md5, (const char*)s->preMaster, sizeof(s->preMaster));
        CryptSha1Init(&sha1);
        tmp[0] = tmp[1] = tmp[2] = (unsigned char)('A' + i);
        CryptSha1Update(&sha1, tmp, i + 1);
        CryptSha1Update(&sha1, s->preMaster, sizeof(s->preMaster));
        CryptSha1Update(&sha1, s->clientRandom, sizeof(s->clientRandom));
        CryptSha1Update(&sha1, s->serverRandom, sizeof(s->serverRandom));
        CryptSha1Final(&sha1, tmp, 20);
        CryptMD5Update(&md5, (const char*)tmp, 20);
        CryptMD5Final(&md5, s->masterSecret + i * 16, 16);
    }

    memset(s->preMaster, 0, sizeof(s->preMaster));

    for (i = 0; i < 8; ++i) {
        CryptMD5Init(&md5);
        CryptMD5Update(&md5, (const char*)s->masterSecret, sizeof(s->masterSecret));
        CryptSha1Init(&sha1);
        memset(tmp, 'A' + i, i + 1);
        CryptSha1Update(&sha1, tmp, i + 1);
        CryptSha1Update(&sha1, s->masterSecret, sizeof(s->masterSecret));
        CryptSha1Update(&sha1, s->serverRandom, sizeof(s->serverRandom));
        CryptSha1Update(&sha1, s->clientRandom, sizeof(s->clientRandom));
        CryptSha1Final(&sha1, tmp, 20);
        CryptMD5Update(&md5, (const char*)tmp, 20);
        CryptMD5Final(&md5, s->keyBlock + i * 16, 16);
    }

    unsigned char* p = s->keyBlock;
    s->writeMac = p;
    p += s->suite->mac;
    s->readMac = p;
    p += s->suite->mac;
    s->writeKey = p;
    p += 16;
    s->readKey = p;

    hdr[0] = 0x10;
    hdr[1] = 0;
    hdr[2] = (unsigned char)(s->keyModSize >> 8);
    hdr[3] = (unsigned char)s->keyModSize;
    ProtoSSLBuildRecord(ssl, 0x16, hdr, 4, (const unsigned char*)rsa.data, s->keyModSize);
    return 0x17;
}

int ProtoSSLRecvDummy(ProtoSSLRef* ssl) {
    unsigned char tmp[4];
    ProtoSSLBuildRecord(ssl, 0x17, 0, 0, tmp, 4);
    return 0;
}

}
