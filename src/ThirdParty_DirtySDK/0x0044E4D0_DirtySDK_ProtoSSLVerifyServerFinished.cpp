#include <string.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"

namespace DirtySDK {

extern char g_ssl3SenderServer[];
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
};

struct ProtoSSLRef {
    char pad00[0x11c];
    int state;
    int pad120;
    ProtoSSLSession* session;
};

struct Digest20 {
    int data[5];
};

struct Digest16 {
    int data[4];
};

// FUNCTION: 0x0044E4D0
static int ProtoSSLVerifyServerFinished(ProtoSSLRef* ssl, const unsigned char* body) {
    ProtoSSLSession* s = ssl->session;
    Digest20 shaOut;
    CryptMD5 md5;
    CryptSha1 sha1;
    Digest16 md5Out;
    Digest20 digest;

    md5 = s->md5;
    CryptMD5Update(&md5, g_ssl3SenderServer, 4);
    CryptMD5Update(&md5, (const char*)s->masterSecret, 48);
    CryptMD5Update(&md5, g_ssl3MacPad1, 48);
    CryptMD5Final(&md5, (unsigned char*)&digest, 16);
    CryptMD5Init(&md5);
    CryptMD5Update(&md5, (const char*)s->masterSecret, 48);
    CryptMD5Update(&md5, g_ssl3MacPad2, 48);
    CryptMD5Update(&md5, (const char*)&digest, 16);
    CryptMD5Final(&md5, (unsigned char*)&md5Out, 16);

    sha1 = s->sha1;
    CryptSha1Update(&sha1, g_ssl3SenderServer, 4);
    CryptSha1Update(&sha1, s->masterSecret, 48);
    CryptSha1Update(&sha1, g_ssl3MacPad1, 40);
    CryptSha1Final(&sha1, (unsigned char*)&digest, 20);
    CryptSha1Init(&sha1);
    CryptSha1Update(&sha1, s->masterSecret, 48);
    CryptSha1Update(&sha1, g_ssl3MacPad2, 40);
    CryptSha1Update(&sha1, &digest, 20);
    CryptSha1Final(&sha1, (unsigned char*)&shaOut, 20);

    if (memcmp(&md5Out, body, 16) == 0 && memcmp(&shaOut, body + 16, 20) == 0) {
        return 0x1e;
    }
    return 0x1004;
}

void ProtoSSLUpdate(ProtoSSLRef* ssl) {
    unsigned char buf[36];
    ssl->state = ProtoSSLVerifyServerFinished(ssl, buf);
}

}
