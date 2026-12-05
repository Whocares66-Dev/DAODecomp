// TOOLCHAIN: rtm
#include "DirtySDK/ProtoSSLCertificate.h"
#include <new>
#include "DirtySDK/SocketLookup.h"
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/CryptState.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/Socket.h"
#include "DirtySDK/Util.h"
#include "DirtySDK/Crypt.h"
#include <string.h>
#include <stdlib.h>
#pragma hdrstop

namespace DirtySDK
{
struct ProtoSSLSuite
{
    unsigned char idHi;
    unsigned char idLo;
    unsigned char pad02;
    unsigned char cipher;
    unsigned char mac;
};

struct ProtoSSLSession
{
    int unk00;
    union {
        int writeSeq;
        unsigned char writeSeqBytes[4];
    };
    int sendOff;
    int sendLen;
    int readSeq;
    int recvDone;
    int recvLen;
    int recvOff;
    const ProtoSSLSuite *suite;
    unsigned char clientRandom[32];
    unsigned char serverRandom[32];
    unsigned char preMaster[48];
    unsigned char masterSecret[48];
    unsigned char keyBlock[128];
    unsigned char *readMac;
    unsigned char *writeMac;
    unsigned char *readKey;
    unsigned char *writeKey;
    CryptMD5 md5;
    CryptSha1 sha1;
    CryptArc4 readCipher;
    CryptArc4 writeCipher;
    ProtoSSLCert cert;
    unsigned char sendData[0x4000];
    unsigned char recvData[0x4000];
};

struct ProtoSSLRef
{
    SocketRec *sock;
    SocketLookupRec *lookup;
    int memGroup;
    char hostName[256];
    unsigned char addr[16];
    int state;
    int error;
    ProtoSSLSession *session;
};

// Lookup record of SocketLookup: +4 the resolved address (0 on failure), +8
// done test, +0xc release.
struct MacHeader
{
    unsigned char seq0, seq1, seq2, seq3, seq4, seq5, seq6, seq7;
    unsigned char type;
    unsigned char lenHi;
    unsigned char lenLo;
};

struct Digest20
{
    int data[5];
};

struct Buf256
{
    int data[64];
};

union HashCtx {
    CryptMD5 md5;
    CryptSha1 sha1;
};

struct Work
{
    int a[28];
};

struct Header
{
    unsigned char b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10;
};

struct OidEntry
{
    int id;
    int length;
    unsigned char oid[16];
};

struct Buffer256
{
    int data[64];
};

struct Digest16
{
    int data[4];
};

unsigned int g_protoSslPrngSeed[4];
} // namespace DirtySDK

namespace DirtySDK
{

extern const unsigned char g_ssl3MacPad1[48] = {
    0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36,
    0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36,
    0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36, 0x36,
};

extern const unsigned char g_ssl3MacPad2[48] = {
    0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C,
    0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C,
    0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C, 0x5C,
};

extern const ProtoSSLSuite g_sslCipherSuites[2] = {
    {0x00, 0x05, 0x01, 0x01, 0x14},
    {0x00, 0x04, 0x01, 0x01, 0x10},
};

extern const OidEntry g_asn1OidTable[10] = {
    {1, 3, {0x55, 0x04, 0x06}},
    {3, 3, {0x55, 0x04, 0x07}},
    {2, 3, {0x55, 0x04, 0x08}},
    {4, 3, {0x55, 0x04, 0x0A}},
    {5, 3, {0x55, 0x04, 0x0B}},
    {6, 3, {0x55, 0x04, 0x03}},
    {7, 9, {0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x01}},
    {8, 9, {0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x04}},
    {9, 9, {0x2A, 0x86, 0x48, 0x86, 0xF7, 0x0D, 0x01, 0x01, 0x05}},
    {0, 0, {0}},
};

static const unsigned char s_trustedModulus0[128] = {
    0x92, 0x75, 0xA1, 0x5B, 0x08, 0x02, 0x40, 0xB8, 0x9B, 0x40, 0x2F, 0xD5, 0x9C, 0x71, 0xC4, 0x51, 0x58, 0x71, 0xD8,
    0xF0, 0x2D, 0x93, 0x7F, 0xD3, 0x0C, 0x8B, 0x1C, 0x7D, 0xF9, 0x2A, 0x04, 0x86, 0xF1, 0x90, 0xD1, 0x31, 0x0A, 0xCB,
    0xD8, 0xD4, 0x14, 0x12, 0x90, 0x3B, 0x35, 0x6A, 0x06, 0x51, 0x49, 0x4C, 0xC5, 0x75, 0xEE, 0x0A, 0x46, 0x29, 0x80,
    0xF0, 0xD5, 0x3A, 0x51, 0xBA, 0x5D, 0x6A, 0x19, 0x37, 0x33, 0x43, 0x68, 0x25, 0x2D, 0xFE, 0xDF, 0x95, 0x26, 0x36,
    0x7C, 0x43, 0x64, 0xF1, 0x56, 0x17, 0x0E, 0xF1, 0x67, 0xD5, 0x69, 0x54, 0x20, 0xFB, 0x3A, 0x55, 0x93, 0x5D, 0xD4,
    0x97, 0xBC, 0x3A, 0xD5, 0x8F, 0xD2, 0x44, 0xC5, 0x9A, 0xFF, 0xCD, 0x0C, 0x31, 0xDB, 0x9D, 0x94, 0x7C, 0xA6, 0x66,
    0x66, 0xFB, 0x4B, 0xA7, 0x5E, 0xF8, 0x64, 0x4E, 0x28, 0xB1, 0xA6, 0xB8, 0x73, 0x95,
};

static const unsigned char s_trustedModulus1[125] = {
    0x92, 0xCE, 0x7A, 0xC1, 0xAE, 0x83, 0x3E, 0x5A, 0xAA, 0x89, 0x83, 0x57, 0xAC, 0x25, 0x01, 0x76, 0x0C, 0xAD,
    0xAE, 0x8E, 0x2C, 0x37, 0xCE, 0xEB, 0x35, 0x78, 0x64, 0x54, 0x03, 0xE5, 0x84, 0x40, 0x51, 0xC9, 0xBF, 0x8F,
    0x08, 0xE2, 0x8A, 0x82, 0x08, 0xD2, 0x16, 0x86, 0x37, 0x55, 0xE9, 0xB1, 0x21, 0x02, 0xAD, 0x76, 0x68, 0x81,
    0x9A, 0x05, 0xA2, 0x4B, 0xC9, 0x4B, 0x25, 0x66, 0x22, 0x56, 0x6C, 0x88, 0x07, 0x8F, 0xF7, 0x81, 0x59, 0x6D,
    0x84, 0x07, 0x65, 0x70, 0x13, 0x71, 0x76, 0x3E, 0x9B, 0x77, 0x4C, 0xE3, 0x50, 0x89, 0x56, 0x98, 0x48, 0xB9,
    0x1D, 0xA7, 0x29, 0x1A, 0x13, 0x2E, 0x4A, 0x11, 0x59, 0x9C, 0x1E, 0x15, 0xD5, 0x49, 0x54, 0x2C, 0x73, 0x3A,
    0x69, 0x82, 0xB1, 0x97, 0x39, 0x9C, 0x6D, 0x70, 0x67, 0x48, 0xE5, 0xDD, 0x2D, 0xD6, 0xC8, 0x1E, 0x7B,
};

static const unsigned char s_trustedModulus2[128] = {
    0xC1, 0x5D, 0xB1, 0x58, 0x67, 0x08, 0x62, 0xEE, 0xA0, 0x9A, 0x2D, 0x1F, 0x08, 0x6D, 0x91, 0x14, 0x68, 0x98, 0x0A,
    0x1E, 0xFE, 0xDA, 0x04, 0x6F, 0x13, 0x84, 0x62, 0x21, 0xC3, 0xD1, 0x7C, 0xCE, 0x9F, 0x05, 0xE0, 0xB8, 0x01, 0xF0,
    0x4E, 0x34, 0xEC, 0xE2, 0x8A, 0x95, 0x04, 0x64, 0xAC, 0xF1, 0x6B, 0x53, 0x5F, 0x05, 0xB3, 0xCB, 0x67, 0x80, 0xBF,
    0x42, 0x02, 0x8E, 0xFE, 0xDD, 0x01, 0x09, 0xEC, 0xE1, 0x00, 0x14, 0x4F, 0xFC, 0xFB, 0xF0, 0x0C, 0xDD, 0x43, 0xBA,
    0x5B, 0x2B, 0xE1, 0x1F, 0x80, 0x70, 0x99, 0x15, 0x57, 0x93, 0x16, 0xF1, 0x0F, 0x97, 0x6A, 0xB7, 0xC2, 0x68, 0x23,
    0x1C, 0xCC, 0x4D, 0x59, 0x30, 0xAC, 0x51, 0x1E, 0x3B, 0xAF, 0x2B, 0xD6, 0xEE, 0x63, 0x45, 0x7B, 0xC5, 0xD9, 0x5F,
    0x50, 0xD2, 0xE3, 0x50, 0x0F, 0x3A, 0x88, 0xE7, 0xBF, 0x14, 0xFD, 0xE0, 0xC7, 0xB9,
};

static const unsigned char s_trustedModulus3[256] = {
    0x95, 0xC3, 0x21, 0x12, 0x8E, 0x40, 0xC5, 0x0D, 0x01, 0x5F, 0x76, 0x5E, 0x66, 0x94, 0xD9, 0x73, 0x2C, 0x58, 0x19,
    0x22, 0xB8, 0xC9, 0xFC, 0x7A, 0x39, 0x90, 0x2A, 0x77, 0x72, 0x7C, 0x1D, 0x3E, 0xF7, 0xD8, 0x55, 0xE3, 0xAF, 0x42,
    0xCB, 0x87, 0x30, 0x02, 0xDC, 0x5B, 0xAC, 0x70, 0xE6, 0xB8, 0x44, 0xB4, 0x2B, 0x35, 0xEB, 0x93, 0xD2, 0x17, 0x05,
    0x7E, 0xCB, 0x46, 0xD6, 0x5C, 0x53, 0xA0, 0x32, 0x51, 0x9D, 0x74, 0x64, 0x58, 0xF9, 0x0C, 0x9A, 0x00, 0xEA, 0x5E,
    0x44, 0x49, 0x64, 0x72, 0xF4, 0xCD, 0x10, 0xE2, 0x85, 0x0A, 0xF9, 0x34, 0xEE, 0xB3, 0x88, 0x66, 0xA9, 0xA5, 0xA4,
    0x5A, 0xD0, 0x0E, 0x98, 0x7F, 0x58, 0x0D, 0x2B, 0x52, 0xBB, 0x86, 0xA9, 0x7E, 0x2E, 0xFA, 0xB2, 0x48, 0x7C, 0x8D,
    0xDB, 0x2D, 0x5F, 0x01, 0x75, 0xA2, 0x8D, 0x06, 0x3B, 0x8B, 0xB4, 0x61, 0x07, 0xC9, 0xBE, 0x22, 0x99, 0xF8, 0x1B,
    0xD1, 0xB5, 0x57, 0x66, 0x04, 0x4D, 0x35, 0xF4, 0x91, 0x71, 0x96, 0xB5, 0x99, 0x08, 0x25, 0x9B, 0x97, 0xC8, 0x3A,
    0xF3, 0x20, 0xB1, 0xDD, 0x9E, 0x98, 0x0C, 0x4A, 0x63, 0xB7, 0xA6, 0xCE, 0xB0, 0x01, 0xCE, 0xF8, 0x93, 0x6A, 0xF3,
    0x0C, 0x6E, 0x9F, 0xB1, 0xE9, 0x84, 0x7B, 0x81, 0x98, 0x41, 0xE6, 0x81, 0xDC, 0x3D, 0x2C, 0xE7, 0xB4, 0x6B, 0xE3,
    0x9E, 0xFC, 0x08, 0x16, 0xD7, 0xB3, 0xD5, 0xB9, 0x66, 0x12, 0x99, 0x7C, 0x6D, 0x71, 0xC8, 0x4D, 0xBE, 0xC7, 0x0F,
    0xE3, 0xFB, 0x37, 0xAD, 0xD5, 0x75, 0x87, 0x21, 0x6B, 0x86, 0xD0, 0x44, 0x14, 0x5A, 0x54, 0x79, 0x39, 0x96, 0x69,
    0x56, 0xC9, 0xB9, 0x31, 0xCD, 0x89, 0x61, 0x58, 0xE1, 0xD9, 0x76, 0x05, 0x05, 0xAD, 0xF7, 0xB9, 0x02, 0xAF, 0xA7,
    0xFD, 0x47, 0x91, 0xA2, 0x22, 0x34, 0x5A, 0x31, 0xD1,
};

const CertKey g_sslTrustedCertificates[5] = {
    {"US",
     "California",
     "Redwood City",
     "Electronic Arts, Inc.",
     "Online Technology Group",
     "OTG3 Certificate Authority",
     s_trustedModulus0,
     0x80,
     {0, 0, 0, 3}},
    {"US",
     "",
     "",
     "RSA Data Security, Inc.",
     "Secure Server Certification Authority",
     "",
     s_trustedModulus1,
     0x7D,
     {0, 1, 0, 1}},
    {"US", "", "", "Equifax", "Equifax Secure Certificate Auth", "", s_trustedModulus2, 0x80, {0, 1, 0, 1}},
    {"US", "", "", "VeriSign, Inc.", "", "VeriSign Class 3 Secure Server ", s_trustedModulus3, 0x100, {0, 1, 0, 1}},
    {0, 0, 0, 0, 0, 0, 0, 0, {0, 0, 0, 0}},
};

extern const char g_ssl3SenderClient[8] = "CLNT";

extern const char g_ssl3SenderServer[8] = "SRVR";

// FUNCTION: 0x0044C280
static void ProtoSSLMixRandom(unsigned char *buf, int len, CryptArc4 *state)
{
    int i;
    if (g_protoSslPrngSeed[0] == 0)
    {
        g_protoSslPrngSeed[0] = NetTick();
    }
    g_protoSslPrngSeed[1] += NetTick();
    g_protoSslPrngSeed[2] += 1;
    for (i = 0; i < 32; ++i)
    {
        g_protoSslPrngSeed[3] += ((unsigned int *)&i)[i];
    }
    if (buf != 0)
    {
        CryptArc4Init(state, (const unsigned char *)g_protoSslPrngSeed, 16, 3);
        CryptArc4Apply(state, buf, len);
    }
}

// FUNCTION: 0x0044C2F0
static unsigned int ProtoSSLReset(ProtoSSLRef *ref, int secure)
{
    if (ref->sock != 0)
    {
        SocketClose(ref->sock);
        ref->sock = 0;
    }
    if (ref->lookup != 0)
    {
        ref->lookup->release(ref->lookup);
        ref->lookup = 0;
    }
    ref->state = 0;
    ref->error = 1;
    if (secure == 0)
    {
        if (ref->session != 0)
        {
            FESL::Free(ref->session, 0x7073736c, ref->memGroup);
            ref->session = 0;
        }
    }
    else if (ref->session == 0)
    {
        ref->session = (ProtoSSLSession *)FESL::Alloc(0x8958, 0x7073736c, ref->memGroup);
        if (ref->session != 0)
        {
            memset(ref->session, 0, 0x8958);
        }
    }
    ProtoSSLSession *s = ref->session;
    if (s != 0)
    {
        if (g_protoSslPrngSeed[0] == 0)
        {
            g_protoSslPrngSeed[0] = NetTick();
        }
        g_protoSslPrngSeed[1] += NetTick();
        g_protoSslPrngSeed[2] += 1;
        int i;
        for (i = 0; i < 32; ++i)
        {
            g_protoSslPrngSeed[3] += (&i)[i];
        }
        s->sendOff = 0;
        s->sendLen = 0;
        s->writeSeq = 0;
        s->recvDone = 0;
        s->recvLen = 0;
        s->readSeq = 0;
        CryptMD5Init(&s->md5);
        CryptSha1Init(&s->sha1);
    }
    if (secure != 0 && s == 0)
    {
        return -8;
    }
    return 0;
}

// FUNCTION: 0x0044C420
static int ProtoSSLBuildRecord(ProtoSSLRef *ssl, int type, const unsigned char *hdr, int hdrLen,
                               const unsigned char *payload, int payloadLen)
{
    ProtoSSLSession *s = ssl->session;
    unsigned char *dst = s->sendData + 5;
    s->sendData[0] = (unsigned char)type;
    s->sendData[1] = 3;
    s->sendData[2] = 0;
    memcpy(dst, hdr, hdrLen);
    memcpy(dst + hdrLen, payload, payloadLen);
    int total = hdrLen + payloadLen;
    if ((unsigned char)type == 0x16)
    {
        CryptMD5Update(&s->md5, (const char *)dst, total);
        CryptSha1Update(&s->sha1, dst, total);
    }
    if (ssl->state >= 0x18 && ssl->state <= 0x1e && s->suite != 0)
    {
        MacHeader macHdr;
        Digest20 digest;
        HashCtx ctx;
        unsigned char *seq = (unsigned char *)&s->writeSeq;
        macHdr.seq0 = 0;
        macHdr.seq1 = 0;
        macHdr.seq2 = 0;
        macHdr.seq3 = 0;
        macHdr.seq4 = seq[3];
        macHdr.seq5 = seq[2];
        macHdr.seq6 = seq[1];
        macHdr.seq7 = seq[0];
        macHdr.type = s->sendData[0];
        macHdr.lenHi = (unsigned char)(total >> 8);
        macHdr.lenLo = (unsigned char)total;
        if (s->suite->mac == 16)
        {
            CryptMD5Init(&ctx.md5);
            CryptMD5Update(&ctx.md5, (const char *)s->writeMac, 16);
            CryptMD5Update(&ctx.md5, g_ssl3MacPad1, 48);
            CryptMD5Update(&ctx.md5, (const char *)&macHdr, 11);
            CryptMD5Update(&ctx.md5, (const char *)dst, total);
            CryptMD5Final(&ctx.md5, (unsigned char *)&digest, 16);
            CryptMD5Init(&ctx.md5);
            CryptMD5Update(&ctx.md5, (const char *)s->writeMac, 16);
            CryptMD5Update(&ctx.md5, g_ssl3MacPad2, 48);
            CryptMD5Update(&ctx.md5, (const char *)&digest, 16);
            CryptMD5Final(&ctx.md5, dst + total, 16);
            total += 16;
        }
        if (s->suite->mac == 20)
        {
            CryptSha1Init(&ctx.sha1);
            CryptSha1Update(&ctx.sha1, s->writeMac, 20);
            CryptSha1Update(&ctx.sha1, g_ssl3MacPad1, 40);
            CryptSha1Update(&ctx.sha1, &macHdr, 11);
            CryptSha1Update(&ctx.sha1, dst, total);
            CryptSha1Final(&ctx.sha1, (unsigned char *)&digest, 20);
            CryptSha1Init(&ctx.sha1);
            CryptSha1Update(&ctx.sha1, s->writeMac, 20);
            CryptSha1Update(&ctx.sha1, g_ssl3MacPad2, 40);
            CryptSha1Update(&ctx.sha1, &digest, 20);
            CryptSha1Final(&ctx.sha1, dst + total, 20);
            total += 20;
        }
        if (s->suite->cipher == 1)
        {
            CryptArc4Apply(&s->writeCipher, dst, total);
        }
    }
    s->writeSeq += 1;
    s->sendData[3] = (unsigned char)(total >> 8);
    s->sendData[4] = (unsigned char)total;
    s->sendLen = total + 5;
    s->sendOff = 0;
    return 0;
}

// FUNCTION: 0x0044C6E0
unsigned int ProtoSSLProcessRecord(ProtoSSLRef *ssl)
{
    ProtoSSLSession *s = ssl->session;
    s->recvOff = s->recvLen;
    int len = s->recvLen;
    if (s->recvDone != len)
        return -1;
    if (s->recvData[0] < 0x14 || s->recvData[0] > 0x17)
        return -2;
    if (s->recvData[1] != 3 || s->recvData[2] != 0)
        return -3;
    if (len != ((s->recvData[3] << 8) | s->recvData[4]) + 5)
        return -4;
    s->recvOff = 5;
    if (ssl->state >= 0x1a && ssl->state <= 0x1e && s->suite)
    {
        if (s->suite->cipher == 1)
            CryptArc4Apply(&s->readCipher, s->recvData + 5, s->recvLen - 5);
        int n = s->recvLen - s->recvOff;
        if (n < s->suite->mac)
            return -4;
        n -= s->suite->mac;
        s->recvLen = s->recvOff + n;
        s->recvDone = s->recvLen;
        Header h;
        h.b4 = ((unsigned char *)&s->readSeq)[3];
        h.b5 = ((unsigned char *)&s->readSeq)[2];
        h.b6 = ((unsigned char *)&s->readSeq)[1];
        h.b7 = ((unsigned char *)&s->readSeq)[0];
        h.b8 = s->recvData[0];
        h.b0 = 0;
        h.b1 = 0;
        h.b2 = 0;
        h.b3 = 0;
        h.b9 = n >> 8;
        h.b10 = n;
        Work w;
        unsigned char *digest = (unsigned char *)&w;
        CryptMD5 *md = (CryptMD5 *)(digest + 20);
        CryptSha1 *sh = (CryptSha1 *)(digest + 20);
        if (s->suite->mac == 16)
        {
            CryptMD5Init(md);
            CryptMD5Update(md, s->readMac, 16);
            CryptMD5Update(md, g_ssl3MacPad1, 48);
            CryptMD5Update(md, &h, 11);
            CryptMD5Update(md, s->recvData + s->recvOff, s->recvLen - s->recvOff);
            CryptMD5Final(md, digest, 16);
            CryptMD5Init(md);
            CryptMD5Update(md, s->readMac, 16);
            CryptMD5Update(md, g_ssl3MacPad2, 48);
            CryptMD5Update(md, digest, 16);
            CryptMD5Final(md, digest, 16);
            if (memcmp(digest, s->recvData + s->recvLen, 16) != 0)
                return -5;
        }
        if (s->suite->mac == 20)
        {
            CryptSha1Init(sh);
            CryptSha1Update(sh, s->readMac, 20);
            CryptSha1Update(sh, g_ssl3MacPad1, 40);
            CryptSha1Update(sh, &h, 11);
            CryptSha1Update(sh, s->recvData + s->recvOff, s->recvLen - s->recvOff);
            CryptSha1Final(sh, digest, 20);
            CryptSha1Init(sh);
            CryptSha1Update(sh, s->readMac, 20);
            CryptSha1Update(sh, g_ssl3MacPad2, 40);
            CryptSha1Update(sh, digest, 20);
            CryptSha1Final(sh, digest, 20);
            if (memcmp(digest, s->recvData + s->recvLen, 20) != 0)
                return -6;
        }
    }
    if (s->recvData[0] == 0x16 && ssl->state < 0x1a)
    {
        CryptMD5Update(&s->md5, s->recvData + s->recvOff, s->recvLen - s->recvOff);
        CryptSha1Update(&s->sha1, s->recvData + s->recvOff, s->recvLen - s->recvOff);
    }
    ++s->readSeq;
    return 0;
}

// FUNCTION: 0x0044CB80
static unsigned char *ProtoSSLFindHandshakeMessage(ProtoSSLRef *ssl, unsigned char type)
{
    ProtoSSLSession *s = ssl->session;
    unsigned char *p = s->recvData + s->recvOff;
    if (p[0] != type)
    {
        return 0;
    }
    int len = (p[1] << 16) | (p[2] << 8) | p[3];
    if (s->recvOff + len + 4 > s->recvLen)
    {
        return 0;
    }
    s->recvOff += len + 4;
    return p + 4;
}

// FUNCTION: 0x0044CBD0
static void ProtoSSLRsaRecoverDigest(const CertKey *key, const unsigned char *sig, unsigned int sigLen,
                                     unsigned char *out, int outLen)
{
    int rsaStorage[0x614 / sizeof(int)];
    CryptRSA &rsa = *new (rsaStorage) CryptRSA;
    CryptRSAInit(&rsa, key->modulus, key->modulusLen, &key->exponent, 4);
    CryptRSAInitSignature(&rsa, sig, sigLen);
    CryptRSAEncrypt(&rsa);
    memcpy(out, rsa.data + ((sigLen & ~1u) - outLen), outLen);
}

// FUNCTION: 0x0044CC40
static unsigned char *ProtoSSLAsn1ReadLength(unsigned char *data, const unsigned char *end, unsigned int *tag,
                                             int *length)
{
    if (length != 0)
    {
        *length = 0;
    }
    if (tag != 0)
    {
        *tag = 0;
    }
    if (data == 0)
    {
        return 0;
    }
    if (data == end)
    {
        return 0;
    }
    if (tag != 0)
    {
        *tag = *data;
    }
    ++data;
    if (data == end)
    {
        return 0;
    }
    unsigned int val = *data++;
    if (val > 0x7f)
    {
        int count = val & 0x7f;
        val = 0;
        while (count > 0)
        {
            if (data == end)
            {
                return 0;
            }
            val = (val << 8) | *data++;
            --count;
        }
    }
    if (length != 0)
    {
        *length = (int)val;
    }
    return data;
}

// FUNCTION: 0x0044CCB0
int ProtoSSLFindOid(const unsigned char *oid, int length)
{
    int i = 0;
    int result = 0;
    do
    {
        if (length >= g_asn1OidTable[i].length && memcmp(oid, g_asn1OidTable[i].oid, g_asn1OidTable[i].length) == 0)
        {
            result = g_asn1OidTable[i].id;
            break;
        }
        ++i;
    } while (g_asn1OidTable[i].id != 0);
    return result;
}

static inline void ParseString(const unsigned char *src, int srcLen, char *dst, int dstLen)
{
    while (srcLen > 0 && dstLen > 1)
    {
        *dst++ = (char)*src++;
        --srcLen;
        --dstLen;
    }
    if (dstLen > 0)
    {
        *dst = '\0';
    }
}

// FUNCTION: 0x0044CD90
int __cdecl ProtoSSLParseCertificate(void *sslVoid, void *certVoid, unsigned char *pData, int length)
{
    ProtoSSLCert *cert = (ProtoSSLCert *)certVoid;
    unsigned int iType;
    enum NameAttribute
    {
        NameCountry = 1,
        NameState = 2,
        NameCity = 3,
        NameOrganization = 4,
        NameUnit = 5,
        NameCommonName = 6
    };
    int nameAttribute;
    int subjectAttribute;
    unsigned char *pInfData;
    int iInfSize;
    unsigned char *pInfSkip;
    unsigned char *pSigSkip;
    unsigned char *pIssSkip;
    unsigned char *pSubSkip;
    unsigned char *pKeySkip;
    unsigned char *pLast = pData + length;

    memset(cert, 0, sizeof(*cert));

    pData = ProtoSSLAsn1ReadLength(pData, pLast, &iType, &length);
    if (pData == 0 || iType != 0x30)
    {
        return -1;
    }

    pInfData = pData;
    pData = ProtoSSLAsn1ReadLength(pData, pLast, &iType, &length);
    if (pData == 0 || iType != 0x30)
    {
        return -2;
    }
    iInfSize = length + 4;
    pInfSkip = pData + length;

    if (*pData != 2)
    {
        pData = ProtoSSLAsn1ReadLength(pData, pLast, 0, &length);
        if (pData == 0)
        {
            return -3;
        }
        pData += length;
    }

    pData = ProtoSSLAsn1ReadLength(pData, pInfSkip, &iType, &length);
    if (pData == 0 || length < 0 || (unsigned int)length > sizeof(cert->serialData))
    {
        return -4;
    }
    cert->serialSize = length;
    memcpy(cert->serialData, pData, length);
    pData += length;

    pData = ProtoSSLAsn1ReadLength(pData, pInfSkip, &iType, &length);
    if (pData == 0 || iType != 0x30)
    {
        return -5;
    }
    pSigSkip = pData + length;

    pData = ProtoSSLAsn1ReadLength(pData, pInfSkip, &iType, &length);
    if (pData == 0 || iType != 6)
    {
        return -6;
    }
    cert->sigType = ProtoSSLFindOid(pData, length);
    if (cert->sigType == 0)
    {
        return -7;
    }
    pData += length;

    pData = ProtoSSLAsn1ReadLength(pSigSkip, pInfSkip, &iType, &length);
    if (pData == 0 || iType != 0x30)
    {
        return -8;
    }
    pIssSkip = pData + length;

    nameAttribute = 0;
    while ((pData = ProtoSSLAsn1ReadLength(pData, pIssSkip, &iType, &length)) != 0)
    {
        if (iType != 0x30 && iType != 0x31)
        {
            if (iType == 6)
            {
                nameAttribute = ProtoSSLFindOid(pData, length);
            }
            else if (iType == 0x13 || iType == 0x14)
            {
                if (nameAttribute == NameCountry)
                {
                    ParseString(pData, length, cert->issuer.country, sizeof(cert->issuer.country));
                }
                else if (nameAttribute == NameState)
                {
                    ParseString(pData, length, cert->issuer.state, sizeof(cert->issuer.state));
                }
                else if (nameAttribute == NameCity)
                {
                    ParseString(pData, length, cert->issuer.city, sizeof(cert->issuer.city));
                }
                else if (nameAttribute == NameOrganization)
                {
                    ParseString(pData, length, cert->issuer.org, sizeof(cert->issuer.org));
                }
                else if (nameAttribute == NameUnit)
                {
                    ParseString(pData, length, cert->issuer.unit, sizeof(cert->issuer.unit));
                }
                else if (nameAttribute == NameCommonName)
                {
                    ParseString(pData, length, cert->issuer.common, sizeof(cert->issuer.common));
                }
                nameAttribute = 0;
            }
            pData += length;
        }
    }

    pData = ProtoSSLAsn1ReadLength(pIssSkip, pLast, &iType, &length);
    if (pData == 0 || iType != 0x30)
    {
        return -9;
    }

    pData = ProtoSSLAsn1ReadLength(pData, pLast, &iType, &length);
    if (pData == 0 || iType != 0x17)
    {
        return -10;
    }
    ParseString(pData, length, cert->goodFrom, sizeof(cert->goodFrom));
    pData += length;

    pData = ProtoSSLAsn1ReadLength(pData, pLast, &iType, &length);
    if (pData == 0 || iType != 0x17)
    {
        return -11;
    }
    ParseString(pData, length, cert->goodTill, sizeof(cert->goodTill));
    pData += length;

    pData = ProtoSSLAsn1ReadLength(pData, pLast, &iType, &length);
    if (pData == 0 || iType != 0x30)
    {
        return -12;
    }
    pSubSkip = pData + length;

    subjectAttribute = 0;
    while ((pData = ProtoSSLAsn1ReadLength(pData, pSubSkip, &iType, &length)) != 0)
    {
        if (iType != 0x30 && iType != 0x31)
        {
            if (iType == 6)
            {
                subjectAttribute = ProtoSSLFindOid(pData, length);
            }
            else if (iType == 0x13 || iType == 0x14)
            {
                if (subjectAttribute == NameCountry)
                {
                    ParseString(pData, length, cert->subject.country, sizeof(cert->subject.country));
                }
                else if (subjectAttribute == NameState)
                {
                    ParseString(pData, length, cert->subject.state, sizeof(cert->subject.state));
                }
                else if (subjectAttribute == NameCity)
                {
                    ParseString(pData, length, cert->subject.city, sizeof(cert->subject.city));
                }
                else if (subjectAttribute == NameOrganization)
                {
                    ParseString(pData, length, cert->subject.org, sizeof(cert->subject.org));
                }
                else if (subjectAttribute == NameUnit)
                {
                    ParseString(pData, length, cert->subject.unit, sizeof(cert->subject.unit));
                }
                else if (subjectAttribute == NameCommonName)
                {
                    ParseString(pData, length, cert->subject.common, sizeof(cert->subject.common));
                }
                subjectAttribute = 0;
            }
            pData += length;
        }
    }

    pData = ProtoSSLAsn1ReadLength(pSubSkip, pLast, &iType, &length);
    if (pData == 0 || iType != 0x30)
    {
        return -13;
    }

    pData = ProtoSSLAsn1ReadLength(pData, pLast, &iType, &length);
    if (pData == 0 || iType != 0x30)
    {
        return -14;
    }
    pKeySkip = pData + length;

    pData = ProtoSSLAsn1ReadLength(pData, pKeySkip, &iType, &length);
    if (pData == 0 || iType != 6)
    {
        return -15;
    }
    cert->keyType = ProtoSSLFindOid(pData, length);

    pData = ProtoSSLAsn1ReadLength(pKeySkip, pLast, &iType, &length);
    if (pData == 0 || iType != 3 || length < 1 || (unsigned int)length > sizeof(cert->keyData))
    {
        return -16;
    }
    cert->keySize = length - 1;
    memcpy(cert->keyData, pData + 1, length - 1);
    pData += length;

    pData = ProtoSSLAsn1ReadLength(pInfSkip, pSigSkip, &iType, &length);
    if (pData == 0 || iType != 0x30)
    {
        return -18;
    }
    pSigSkip = pData + length;

    pData = ProtoSSLAsn1ReadLength(pData, pSigSkip, &iType, &length);
    if (pData == 0 || iType != 6)
    {
        return -19;
    }
    cert->sigType = ProtoSSLFindOid(pData, length);

    pData = ProtoSSLAsn1ReadLength(pSigSkip, pLast, &iType, &length);
    if (pData == 0 || iType != 3 || length - 1 < 0 || (unsigned int)(length - 1) > sizeof(cert->sigData))
    {
        return -20;
    }
    cert->sigSize = length - 1;
    memcpy(cert->sigData, pData + 1, length - 1);
    pData += length;

    if (cert->keyType == 7)
    {
        pData = ProtoSSLAsn1ReadLength(cert->keyData, cert->keyData + cert->keySize, &iType, &length);
        if (pData == 0 || iType != 0x30)
        {
            return -21;
        }

        pData = ProtoSSLAsn1ReadLength(pData, cert->keyData + cert->keySize, &iType, &length);
        if (pData == 0 || iType != 2 || length < 4 || (unsigned int)length > 0x81)
        {
            return -22;
        }
        if (*pData == 0)
        {
            cert->keyModSize = length - 1;
            memcpy(cert->keyModData, pData + 1, length - 1);
        }
        else
        {
            cert->keyModSize = length;
            memcpy(cert->keyModData, pData, length);
        }
        pData += length;

        pData = ProtoSSLAsn1ReadLength(pData, cert->keyData + cert->keySize, &iType, &length);
        if (pData == 0 || iType != 2 || length < 1 || (unsigned int)length > 0x81)
        {
            return -23;
        }
        if (*pData == 0)
        {
            cert->keyExpSize = length - 1;
            memcpy(cert->keyExpData, pData + 1, length - 1);
        }
        else
        {
            cert->keyExpSize = length;
            memcpy(cert->keyExpData, pData, length);
        }
        pData += length;
    }

    if (strcmp(((ProtoSSLRef *)sslVoid)->hostName, cert->subject.common) != 0)
    {
        return -24;
    }

    const CertKey *ca;
    for (ca = g_sslTrustedCertificates; ca->country != 0; ++ca)
    {
        if (strcmp(ca->country, cert->issuer.country) == 0 && strcmp(ca->state, cert->issuer.state) == 0 &&
            strcmp(ca->city, cert->issuer.city) == 0 && strcmp(ca->org, cert->issuer.org) == 0 &&
            strcmp(ca->common, cert->issuer.common) == 0)
        {
            break;
        }
    }
    if (ca->country == 0)
    {
        return -25;
    }
    if (ca->modulusLen != cert->sigSize)
    {
        return -26;
    }

    HashCtx ctx;
    Digest20 hash1;
    Digest20 hash2;
    int hashLen;
    switch (cert->sigType)
    {
    case 8:
        CryptMD5Init(&ctx.md5);
        CryptMD5Update(&ctx.md5, (const char *)pInfData, iInfSize);
        CryptMD5Final(&ctx.md5, (unsigned char *)&hash1, hashLen = 16);
        break;
    case 9:
        CryptSha1Init(&ctx.sha1);
        CryptSha1Update(&ctx.sha1, pInfData, iInfSize);
        CryptSha1Final(&ctx.sha1, (unsigned char *)&hash1, hashLen = 20);
        break;
    default:
        hashLen = 0;
        break;
    }

    ProtoSSLRsaRecoverDigest(ca, cert->sigData, cert->sigSize, (unsigned char *)&hash2, hashLen);
    return (memcmp(&hash1, &hash2, hashLen) != 0) ? -27 : 0;
}

// FUNCTION: 0x0044DB90
ProtoSSLRef *ProtoSSLCreate()
{
    int group = DirtySDK::DirtyMemGroupQuery();
    ProtoSSLRef *state = (ProtoSSLRef *)FESL::Alloc(0x128, 0x7073736c, group);
    if (!state)
        return 0;
    memset(state, 0, 0x128);
    state->memGroup = group;
    return state;
}

// FUNCTION: 0x0044DBD0
void ProtoSSLDestroy(ProtoSSLRef *ref)
{
    ProtoSSLReset(ref, 0);
    FESL::Free(ref, 0x7073736c, ref->memGroup);
}

// FUNCTION: 0x0044DC00
ProtoSSLRef *ProtoSSLAccept(ProtoSSLRef *listener, int secure, void *address, int *length)
{
    if (secure)
        return 0;
    SocketRec *socket = SocketAccept(listener->sock, (sockaddr *)address, length);
    if (!socket)
        return 0;
    ProtoSSLRef *result = (ProtoSSLRef *)ProtoSSLCreate();
    if (!result)
    {
        SocketClose(socket);
        return 0;
    }
    result->sock = socket;
    memcpy(result->addr, address, *length);
    result->state = 0x1f;
    return result;
}

// FUNCTION: 0x0044DC80
unsigned int __cdecl ProtoSSLConnect(ProtoSSLRef *ref, int secure, const char *host, unsigned int address, int port)
{
    unsigned int result = ProtoSSLReset(ref, secure);
    if (result != 0)
    {
        return result;
    }
    ref->sock = SocketOpen(2, 1, 0);
    if (ref->sock == 0)
    {
        return -9;
    }
    *(unsigned short *)(ref->addr) = 2;
    *(unsigned short *)(ref->addr + 2) = 0;
    *(int *)(ref->addr + 4) = 0;
    *(int *)(ref->addr + 8) = 0;
    *(int *)(ref->addr + 12) = 0;

    if (host == 0)
    {
        host = "";
    }
    unsigned int i;
    for (i = 0; host[i] != '\0' && host[i] != ':' && i < sizeof(ref->hostName) - 1; ++i)
    {
        ref->hostName[i] = host[i];
    }
    ref->hostName[i] = '\0';

    SocketParseDottedQuad(ref->addr, ref->hostName);
    if (((((((unsigned int)ref->addr[4] << 8) | ref->addr[5]) << 8) | ref->addr[6]) << 8 | ref->addr[7]) == 0)
    {
        ref->addr[7] = (unsigned char)address;
        address >>= 8;
        ref->addr[6] = (unsigned char)address;
        address >>= 8;
        ref->addr[5] = (unsigned char)address;
        address >>= 8;
        ref->addr[4] = (unsigned char)address;
    }
    if (host[i] == ':')
    {
        ref->addr[2] = (unsigned char)(atoi(host + i + 1) >> 8);
        ref->addr[3] = (unsigned char)(atoi(host + i + 1));
    }
    else
    {
        ref->addr[2] = (unsigned char)(port >> 8);
        ref->addr[3] = (unsigned char)(port);
    }
    if (((((((unsigned int)ref->addr[4] << 8) | ref->addr[5]) << 8) | ref->addr[6]) << 8 | ref->addr[7]) == 0)
    {
        ref->lookup = SocketLookup(ref->hostName, 30000);
        ref->state = 1;
    }
    else
    {
        ref->state = 2;
    }
    return 0;
}

// FUNCTION: 0x0044DE00
int ProtoSSLDisconnect(ProtoSSLRef *ref)
{
    ProtoSSLReset(ref, ref->session != 0);
    return 0;
}

// FUNCTION: 0x0044DE20
int ProtoSSLSendClientHello(ProtoSSLRef *ssl)
{
    Buffer256 bufStorage;
    unsigned char *buf = (unsigned char *)&bufStorage;
    unsigned char hdr[4];
    ProtoSSLSession *s = ssl->session;
    unsigned char *p = buf;

    *p++ = 3;
    *p++ = 0;
    ProtoSSLMixRandom(s->clientRandom, 32, &s->readCipher);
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

// FUNCTION: 0x0044DED0
static int ProtoSSLParseServerHello(ProtoSSLRef *ssl, const unsigned char *data)
{
    ProtoSSLSession *s = ssl->session;
    if (data[0] != 3 || data[1] != 0)
    {
        return 0x1004;
    }
    data += 2;
    memcpy(s->serverRandom, data, sizeof(s->serverRandom));
    data += 32;
    data += data[0] + 1;
    s->suite = 0;
    for (int i = 0; i < 2; ++i)
    {
        if (data[0] == g_sslCipherSuites[i].idHi && data[1] == g_sslCipherSuites[i].idLo)
        {
            s->suite = &g_sslCipherSuites[i];
            break;
        }
    }
    return 0x15;
}

// FUNCTION: 0x0044DF50
static int ProtoSSLHandleCertificate(ProtoSSLRef *ssl, unsigned char *data)
{
    ProtoSSLSession *s = ssl->session;
    int certLen = (data[3] << 16) | (data[4] << 8) | data[5];
    int chainLen = (data[0] << 16) | (data[1] << 8) | data[2];
    if (certLen > chainLen - 3)
    {
        return 0x1004;
    }
    int res = ProtoSSLParseCertificate(ssl, &s->cert, data + 6, certLen);
    return (res < 0) ? 0x1003 : 0x15;
}

// FUNCTION: 0x0044DFC0
int __cdecl ProtoSSLSendClientKeyExchange(ProtoSSLRef *ssl)
{
    ProtoSSLSession *s = ssl->session;
    int rsaStorage[0x614 / sizeof(int)];
    CryptRSA &rsa = *(CryptRSA *)rsaStorage;
    Buf256 tmpBuf;
    unsigned char *tmp = (unsigned char *)&tmpBuf;
    CryptMD5 md5;
    CryptSha1 sha1;
    unsigned char hdr[4];
    int i;

    ProtoSSLMixRandom(s->preMaster, sizeof(s->preMaster), &s->readCipher);
    s->preMaster[0] = 3;
    s->preMaster[1] = 0;

    CryptRSAInit(&rsa, s->cert.keyModData, s->cert.keyModSize, s->cert.keyExpData, s->cert.keyExpSize);
    CryptRSAInitMaster(&rsa, s->preMaster, sizeof(s->preMaster));
    CryptRSAEncrypt(&rsa);

    for (i = 0; i < 3; ++i)
    {
        CryptMD5Init(&md5);
        CryptMD5Update(&md5, (const char *)s->preMaster, sizeof(s->preMaster));
        CryptSha1Init(&sha1);
        tmp[0] = tmp[1] = tmp[2] = (unsigned char)('A' + i);
        CryptSha1Update(&sha1, tmp, i + 1);
        CryptSha1Update(&sha1, s->preMaster, sizeof(s->preMaster));
        CryptSha1Update(&sha1, s->clientRandom, sizeof(s->clientRandom));
        CryptSha1Update(&sha1, s->serverRandom, sizeof(s->serverRandom));
        CryptSha1Final(&sha1, tmp, 20);
        CryptMD5Update(&md5, (const char *)tmp, 20);
        CryptMD5Final(&md5, s->masterSecret + i * 16, 16);
    }

    memset(s->preMaster, 0, sizeof(s->preMaster));

    for (i = 0; i < 8; ++i)
    {
        CryptMD5Init(&md5);
        CryptMD5Update(&md5, (const char *)s->masterSecret, sizeof(s->masterSecret));
        CryptSha1Init(&sha1);
        memset(tmp, 'A' + i, i + 1);
        CryptSha1Update(&sha1, tmp, i + 1);
        CryptSha1Update(&sha1, s->masterSecret, sizeof(s->masterSecret));
        CryptSha1Update(&sha1, s->serverRandom, sizeof(s->serverRandom));
        CryptSha1Update(&sha1, s->clientRandom, sizeof(s->clientRandom));
        CryptSha1Final(&sha1, tmp, 20);
        CryptMD5Update(&md5, (const char *)tmp, 20);
        CryptMD5Final(&md5, s->keyBlock + i * 16, 16);
    }

    unsigned char *p = s->keyBlock;
    s->writeMac = p;
    p += s->suite->mac;
    s->readMac = p;
    p += s->suite->mac;
    s->writeKey = p;
    p += 16;
    s->readKey = p;

    hdr[0] = 0x10;
    hdr[1] = 0;
    hdr[2] = (unsigned char)(s->cert.keyModSize >> 8);
    hdr[3] = (unsigned char)s->cert.keyModSize;
    ProtoSSLBuildRecord(ssl, 0x16, hdr, 4, (const unsigned char *)rsa.data, s->cert.keyModSize);
    return 0x17;
}

// FUNCTION: 0x0044E280
static int ProtoSSLActivateWriteCipher(ProtoSSLRef *ssl)
{
    ProtoSSLSession *s = ssl->session;
    CryptArc4Init(&s->writeCipher, s->writeKey, 16, 1);
    unsigned char changeCipher[4];
    changeCipher[0] = 1;
    ProtoSSLBuildRecord(ssl, 0x14, changeCipher, 1, 0, 0);
    s->writeSeq = 0;
    return 0x18;
}

// FUNCTION: 0x0044E2D0
int ProtoSSLSendFinished(ProtoSSLRef *ssl)
{
    ProtoSSLSession *s = ssl->session;
    Digest20 digestBuf;
    unsigned char *digest = (unsigned char *)&digestBuf;
    CryptMD5 md5;
    CryptSha1 sha1;
    Buffer256 outBuf;
    unsigned char *out = (unsigned char *)&outBuf;
    unsigned char hdr[4];

    md5 = s->md5;
    CryptMD5Update(&md5, g_ssl3SenderClient, 4);
    CryptMD5Update(&md5, (const char *)s->masterSecret, 48);
    CryptMD5Update(&md5, g_ssl3MacPad1, 48);
    CryptMD5Final(&md5, digest, 16);
    CryptMD5Init(&md5);
    CryptMD5Update(&md5, (const char *)s->masterSecret, 48);
    CryptMD5Update(&md5, g_ssl3MacPad2, 48);
    CryptMD5Update(&md5, (const char *)digest, 16);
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

// FUNCTION: 0x0044E4A0
static int ProtoSSLActivateReadCipher(ProtoSSLRef *ssl)
{
    ProtoSSLSession *s = ssl->session;
    CryptArc4Init(&s->readCipher, s->readKey, 16, 1);
    s->readSeq = 0;
    return 0x1a;
}

// FUNCTION: 0x0044E4D0
static int ProtoSSLVerifyServerFinished(ProtoSSLRef *ssl, const unsigned char *body)
{
    ProtoSSLSession *s = ssl->session;
    Digest20 shaOut;
    CryptMD5 md5;
    CryptSha1 sha1;
    Digest16 md5Out;
    Digest20 digest;

    md5 = s->md5;
    CryptMD5Update(&md5, g_ssl3SenderServer, 4);
    CryptMD5Update(&md5, (const char *)s->masterSecret, 48);
    CryptMD5Update(&md5, g_ssl3MacPad1, 48);
    CryptMD5Final(&md5, (unsigned char *)&digest, 16);
    CryptMD5Init(&md5);
    CryptMD5Update(&md5, (const char *)s->masterSecret, 48);
    CryptMD5Update(&md5, g_ssl3MacPad2, 48);
    CryptMD5Update(&md5, (const char *)&digest, 16);
    CryptMD5Final(&md5, (unsigned char *)&md5Out, 16);

    sha1 = s->sha1;
    CryptSha1Update(&sha1, g_ssl3SenderServer, 4);
    CryptSha1Update(&sha1, s->masterSecret, 48);
    CryptSha1Update(&sha1, g_ssl3MacPad1, 40);
    CryptSha1Final(&sha1, (unsigned char *)&digest, 20);
    CryptSha1Init(&sha1);
    CryptSha1Update(&sha1, s->masterSecret, 48);
    CryptSha1Update(&sha1, g_ssl3MacPad2, 40);
    CryptSha1Update(&sha1, &digest, 20);
    CryptSha1Final(&sha1, (unsigned char *)&shaOut, 20);

    if (memcmp(&md5Out, body, 16) == 0 && memcmp(&shaOut, body + 16, 20) == 0)
    {
        return 0x1e;
    }
    return 0x1004;
}

// FUNCTION: 0x0044E780
void __cdecl ProtoSSLUpdate(ProtoSSLRef *ssl)
{
    struct
    {
        unsigned char b0, b1, b2, b3;
    } alert;
    int progress;
    ProtoSSLSession *buf = ssl->session;

    if (ssl->state == 1 && ssl->lookup->done(ssl->lookup))
    {
        SocketLookupRec *host = ssl->lookup;
        if (host->address == 0)
        {
            ssl->state = 0x1001;
        }
        else
        {
            ssl->state = 2;
            unsigned int a = host->address;
            ssl->addr[7] = (unsigned char)a;
            a >>= 8;
            ssl->addr[6] = (unsigned char)a;
            a >>= 8;
            ssl->addr[5] = (unsigned char)a;
            a >>= 8;
            ssl->addr[4] = (unsigned char)a;
        }
        host->release(host);
        ssl->lookup = 0;
    }
    if (ssl->state == 2)
    {
        SocketConnect(ssl->sock, (const sockaddr *)ssl->addr, 16);
        ssl->state = 3;
    }
    if (ssl->state == 3)
    {
        int r = SocketInfo(ssl->sock, 0x73746174, 0, 0, 0);
        if (r > 0)
        {
            ssl->state = buf ? 0x14 : 0x1f;
            ssl->error = 0;
        }
        if (r < 0)
        {
            ssl->state = 0x1002;
            ssl->error = 1;
        }
    }
    if (ssl->sock)
    {
        do
        {
            int st = ssl->state;
            if (st < 0x14 || st > 0x1e)
                break;
            progress = 0;
            if (buf->sendOff == buf->sendLen)
            {
                if (st == 0x14)
                    ssl->state = ProtoSSLSendClientHello(ssl);
                else if (st == 0x16)
                    ssl->state = ProtoSSLSendClientKeyExchange(ssl);
                else if (st == 0x17)
                    ssl->state = ProtoSSLActivateWriteCipher(ssl);
                else if (st == 0x18)
                    ssl->state = ProtoSSLSendFinished(ssl);
            }
            if (buf->sendOff < buf->sendLen)
            {
                int r = SocketSendto(ssl->sock, (const char *)&buf->sendData[buf->sendOff], buf->sendLen - buf->sendOff,
                                     0, 0, 0);
                if (r > 0)
                {
                    buf->sendOff += r;
                    progress = 1;
                }
                if (buf->sendOff == buf->sendLen)
                {
                    buf->sendLen = 0;
                    buf->sendOff = 0;
                }
            }
            if (buf->recvLen < 5)
            {
                int r = SocketRecvfrom(ssl->sock, (char *)&buf->recvData[buf->recvLen], 5 - buf->recvLen, 0, 0, 0);
                if (r > 0)
                {
                    buf->recvLen += r;
                    buf->recvDone = buf->recvLen;
                }
                if (r < 0)
                    ssl->error = 1;
            }
            if (buf->recvLen == 5)
            {
                if (buf->recvData[1] != 3 || buf->recvData[2] != 0)
                {
                    buf->recvData[3] = 0;
                    buf->recvData[4] = 0;
                }
                buf->recvLen = ((buf->recvData[3] << 8) | buf->recvData[4]) + 5;
            }
            if (buf->recvDone < buf->recvLen)
            {
                int r = SocketRecvfrom(ssl->sock, (char *)&buf->recvData[buf->recvDone], buf->recvLen - buf->recvDone,
                                       0, 0, 0);
                if (r > 0)
                {
                    buf->recvDone += r;
                    progress = 1;
                    if (buf->recvDone == buf->recvLen)
                        r = (int)ProtoSSLProcessRecord(ssl);
                }
                if (r < 0)
                    ssl->error = 1;
            }
            if (buf->recvDone == buf->recvLen && buf->recvOff < buf->recvLen)
            {
                unsigned char type = buf->recvData[0];
                if (type == 0x15)
                {
                    if (buf->recvData[5] == 1 && buf->recvData[6] == 0)
                    {
                        ssl->error = 1;
                        buf->recvOff = 0;
                        buf->recvLen = 0;
                        buf->recvDone = 0;
                    }
                    else
                    {
                        ssl->state = 0x1004;
                    }
                }
                else
                {
                    int s = ssl->state;
                    int ns;
                    if (s == 0x15)
                    {
                        unsigned char *hello = ProtoSSLFindHandshakeMessage(ssl, 2);
                        if (hello)
                        {
                            ns = ProtoSSLParseServerHello(ssl, hello);
                        }
                        else
                        {
                            unsigned char *cert = ProtoSSLFindHandshakeMessage(ssl, 0xb);
                            if (cert)
                            {
                                ns = ProtoSSLHandleCertificate(ssl, cert);
                            }
                            else
                            {
                                unsigned char *done = ProtoSSLFindHandshakeMessage(ssl, 0xc);
                                if (done)
                                {
                                    ns = *done == 1 ? 0x15 : 0x1004;
                                }
                                else
                                {
                                    if (ProtoSSLFindHandshakeMessage(ssl, 0xd))
                                    {
                                        alert.b0 = 1;
                                        alert.b1 = 0x29;
                                        ProtoSSLBuildRecord(ssl, 0x15, &alert.b0, 2, 0, 0);
                                    }
                                    else if (ProtoSSLFindHandshakeMessage(ssl, 0xe))
                                    {
                                        ssl->state = 0x16;
                                    }
                                    goto stateDone;
                                }
                            }
                        }
                    }
                    else if (s == 0x19)
                    {
                        if (type == 0x14)
                        {
                            ssl->state = ProtoSSLActivateReadCipher(ssl);
                            buf->recvOff = buf->recvLen;
                        }
                        goto stateDone;
                    }
                    else if (s == 0x1a)
                    {
                        unsigned char *p = ProtoSSLFindHandshakeMessage(ssl, 0x14);
                        if (!p)
                            goto stateDone;
                        ns = ProtoSSLVerifyServerFinished(ssl, p);
                    }
                    else
                    {
                        goto stateDone;
                    }
                    ssl->state = ns;
                stateDone:;
                }
                if (buf->recvOff >= buf->recvLen)
                {
                    buf->recvOff = 0;
                    buf->recvLen = 0;
                    buf->recvDone = 0;
                }
            }
        } while (progress && ssl->sock);
    }
}

// FUNCTION: 0x0044EB60
int ProtoSSLSend(ProtoSSLRef *ref, const char *data, int len)
{
    int result = -1;
    int *pState = &ref->state;

    if (len < 0)
    {
        len = (int)strlen(data);
    }

    if (*pState == 0x1e)
    {
        result = 0;
        if (ref->session->sendLen == 0)
        {
            if (len > 16000)
            {
                len = 16000;
            }
            ProtoSSLBuildRecord(ref, 0x17, 0, 0, (const unsigned char *)data, len);
            result = len;
            ProtoSSLUpdate(ref);
        }
    }

    if (*pState == 0x1f)
    {
        SocketRec *sock = ref->sock;
        return SocketSendto(sock, data, len, 0, 0, 0);
    }

    return result;
}

// FUNCTION: 0x0044EC00
int ProtoSSLRecv(ProtoSSLRef *ref, char *buf, int len)
{
    ProtoSSLSession *s = ref->session;
    int result = -1;
    if (ref->state == 30)
    {
        result = 0;
        if (s->recvDone == 0 || s->recvDone != s->recvLen)
            ProtoSSLUpdate(ref);
        if (s->recvLen < 5 || s->recvDone < s->recvLen)
        {
            if (ref->error)
            {
                result = -1;
                goto done;
            }
        }
        if (s->recvDone == s->recvLen && s->recvOff < s->recvLen && s->recvData[0] == 0x17)
        {
            result = s->recvLen - s->recvOff;
            if (result > len)
                result = len;
            memcpy(buf, s->recvData + s->recvOff, result);
            s->recvOff += result;
            if (s->recvOff >= s->recvLen)
            {
                s->recvOff = 0;
                s->recvLen = 0;
                s->recvDone = 0;
            }
        }
    }
done:
    if (ref->state == 31)
        result = SocketRecvfrom(ref->sock, buf, len, 0, 0, 0);
    if (result > 0 && result < len)
        buf[result] = 0;
    return result;
}

// FUNCTION: 0x0044ECE0
int ProtoSSLStat(ProtoSSLRef *ref, int select, void *buffer, int length)
{
    int result = -1;
    if (select == 'sock')
    {
        if (buffer && length == 4)
        {
            *(SocketRec **)buffer = ref->sock;
            return 0;
        }
        return -1;
    }
    if (ref->sock)
    {
        result = SocketInfo(ref->sock, select, 0, buffer, length);
        if (select == 'stat')
        {
            int state = ref->state;
            if (state >= 0x1000)
                result = -1;
            if (state == 1 || (result > 0 && state != 0x1f && state != 0x1e))
                result = 0;
        }
    }
    return result;
}
} // namespace DirtySDK
