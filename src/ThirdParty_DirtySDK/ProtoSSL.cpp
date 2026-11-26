#include <string.h>

// From src/ThirdParty_DirtySDK/0x0044C6E0_DirtySDK_ProtoSSLProcessRecord.cpp
// best attempt, score 417 (0 = match), GPT-6.1 Terra (Codex): Best score 417, first difference +0x62; 1171 bytes,
// correct frame and calls. Tried header initialization orders, length validation expressions, RC4 length source and
// return forms; loading length from session for RC4 improved score from 1014 to 429, subtracting 5 in header check
// improved to 417. Remaining differences include validation instruction ordering, zero initialization ordering and
// alignment; suspect source expression and register allocation differences.
namespace DirtySDK
{
struct CryptArc4State;
struct CryptSha1T;
struct CryptMD5T;
void CryptArc4Apply(CryptArc4State*, unsigned char*, int);
void CryptMD5Init(CryptMD5T*);
void CryptMD5Update(CryptMD5T*, const void*, int);
void CryptMD5Final(CryptMD5T*, unsigned char*, int);
void CryptSha1Init(CryptSha1T*);
void CryptSha1Update(CryptSha1T*, const void*, int);
void CryptSha1Final(CryptSha1T*, unsigned char*, int);
extern unsigned char g_ssl3MacPad1[], g_ssl3MacPad2[];
struct Suite {
    char pad[3];
    unsigned char cipher, mac;
};
struct Session {
    char pad0[16];
    int seq, received, length, offset;
    Suite* suite;
    char pad24[0x120];
    unsigned char* secret;
    char pad148[0xc];
    char md5[0x5c];
    char sha[0x5c];
    char arc4[0x474c];
    unsigned char buffer[1];
};
struct ProtoSSL {
    char pad[0x11c];
    int state;
    char pad120[4];
    Session* session;
};
struct Work {
    int a[28];
};
struct Header {
    unsigned char b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10;
};
// FUNCTION: 0x0044C6E0
unsigned int ProtoSSLProcessRecord(ProtoSSL* ssl)
{
    Session* s = ssl->session;
    s->offset = s->length;
    int len = s->length;
    if (s->received != len)
        return -1;
    if (s->buffer[0] < 0x14 || s->buffer[0] > 0x17)
        return -2;
    if (s->buffer[1] != 3 || s->buffer[2] != 0)
        return -3;
    if (len != ((s->buffer[3] << 8) | s->buffer[4]) + 5)
        return -4;
    s->offset = 5;
    if (ssl->state >= 0x1a && ssl->state <= 0x1e && s->suite) {
        if (s->suite->cipher == 1)
            CryptArc4Apply((CryptArc4State*)s->arc4, s->buffer + 5, s->length - 5);
        int n = s->length - s->offset;
        if (n < s->suite->mac)
            return -4;
        n -= s->suite->mac;
        s->length = s->offset + n;
        s->received = s->length;
        Header h;
        h.b4 = ((unsigned char*)&s->seq)[3];
        h.b5 = ((unsigned char*)&s->seq)[2];
        h.b6 = ((unsigned char*)&s->seq)[1];
        h.b7 = ((unsigned char*)&s->seq)[0];
        h.b8 = s->buffer[0];
        h.b0 = 0;
        h.b1 = 0;
        h.b2 = 0;
        h.b3 = 0;
        h.b9 = n >> 8;
        h.b10 = n;
        Work w;
        unsigned char* digest = (unsigned char*)&w;
        CryptMD5T* md = (CryptMD5T*)(digest + 20);
        CryptSha1T* sh = (CryptSha1T*)(digest + 20);
        if (s->suite->mac == 16) {
            CryptMD5Init(md);
            CryptMD5Update(md, s->secret, 16);
            CryptMD5Update(md, g_ssl3MacPad1, 48);
            CryptMD5Update(md, &h, 11);
            CryptMD5Update(md, s->buffer + s->offset, s->length - s->offset);
            CryptMD5Final(md, digest, 16);
            CryptMD5Init(md);
            CryptMD5Update(md, s->secret, 16);
            CryptMD5Update(md, g_ssl3MacPad2, 48);
            CryptMD5Update(md, digest, 16);
            CryptMD5Final(md, digest, 16);
            if (memcmp(digest, s->buffer + s->length, 16))
                return -5;
        }
        if (s->suite->mac == 20) {
            CryptSha1Init(sh);
            CryptSha1Update(sh, s->secret, 20);
            CryptSha1Update(sh, g_ssl3MacPad1, 40);
            CryptSha1Update(sh, &h, 11);
            CryptSha1Update(sh, s->buffer + s->offset, s->length - s->offset);
            CryptSha1Final(sh, digest, 20);
            CryptSha1Init(sh);
            CryptSha1Update(sh, s->secret, 20);
            CryptSha1Update(sh, g_ssl3MacPad2, 40);
            CryptSha1Update(sh, digest, 20);
            CryptSha1Final(sh, digest, 20);
            if (memcmp(digest, s->buffer + s->length, 20))
                return -6;
        }
    }
    if (s->buffer[0] == 0x16 && ssl->state < 0x1a) {
        CryptMD5Update((CryptMD5T*)s->md5, s->buffer + s->offset, s->length - s->offset);
        CryptSha1Update((CryptSha1T*)s->sha, s->buffer + s->offset, s->length - s->offset);
    }
    ++s->seq;
    return 0;
}
}

// From src/ThirdParty_DirtySDK/0x0044CCB0_DirtySDK_ProtoSSLFindOid.cpp
namespace DirtySDK
{
struct OidEntry {
    int id;
    int length;
    unsigned char oid[16];
};
extern OidEntry g_asn1OidTable[];
// FUNCTION: 0x0044CCB0
int ProtoSSLFindOid(const unsigned char* oid, int length)
{
    int i = 0;
    int result = 0;
    do {
        if (length >= g_asn1OidTable[i].length && memcmp(oid, g_asn1OidTable[i].oid, g_asn1OidTable[i].length) == 0) {
            result = g_asn1OidTable[i].id;
            break;
        }
        ++i;
    } while (g_asn1OidTable[i].id != 0);
    return result;
}
}

// From src/ThirdParty_DirtySDK/0x0044DB90_DirtySDK_ProtoSSLCreate.cpp
namespace DirtySDK
{
int DirtyMemGroupQuery();
void* ProtoSSLCreate();
}

namespace FESL
{
void* __cdecl Alloc(unsigned int size, unsigned int tag, int group);
}

// FUNCTION: 0x0044DB90
void* DirtySDK::ProtoSSLCreate()
{
    int group = DirtySDK::DirtyMemGroupQuery();
    void* state = FESL::Alloc(0x128, 0x7073736c, group);
    if (!state)
        return 0;
    memset(state, 0, 0x128);
    *(int*)((char*)state + 8) = group;
    return state;
}

// From src/ThirdParty_DirtySDK/0x0044DC00_DirtySDK_ProtoSSLAccept.cpp
namespace DirtySDK
{
struct ProtoSSLRef {
    void* socket;
    char pad[0x108];
    char address[16];
    int state;
};
void* SocketAccept(void*, void*, int*);
void SocketClose(void*);
void* ProtoSSLCreate();
// FUNCTION: 0x0044DC00
ProtoSSLRef* ProtoSSLAccept(ProtoSSLRef* listener, int secure, void* address, int* length)
{
    if (secure)
        return 0;
    void* socket = SocketAccept(listener->socket, address, length);
    if (!socket)
        return 0;
    ProtoSSLRef* result = (ProtoSSLRef*)ProtoSSLCreate();
    if (!result) {
        SocketClose(socket);
        return 0;
    }
    result->socket = socket;
    memcpy(result->address, address, *length);
    result->state = 0x1f;
    return result;
}
}
