#include <string.h>
#include <stdlib.h>
#include "DirtySDK/Socket.h"
#include "DirtySDK/Crypt.h"
#include "DirtySDK/Net.h"

namespace FESL {
void* __cdecl Alloc(unsigned int size, unsigned int tag, int group);
void __cdecl Free(void* p, unsigned int tag, int group);
}

namespace DirtySDK {

extern unsigned int DAT_00c1e740;
extern unsigned int DAT_00c1e744;
extern unsigned int DAT_00c1e748;
extern unsigned int DAT_00c1e74c;

struct SocketLookupRec {
    char pad0[0x0c];
    void (*freeFunc)(SocketLookupRec*);
};

struct ProtoSSLSession {
    int pad0;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    char pad1c[0x138];
    char md5[0x5c];
    char sha1[0x5c];
};

struct ProtoSSLRef {
    SocketRec* sock;
    SocketLookupRec* host;
    int memGroup;
    char hostName[0x100];
    unsigned char addr[0x10];
    int state;
    int unk120;
    ProtoSSLSession* session;
};

static unsigned int ProtoSSLReset(ProtoSSLRef* ref, int secure) {
    if (ref->sock != 0) {
        SocketClose(ref->sock);
        ref->sock = 0;
    }
    if (ref->host != 0) {
        ref->host->freeFunc(ref->host);
        ref->host = 0;
    }
    ref->state = 0;
    ref->unk120 = 1;
    if (secure == 0) {
        if (ref->session != 0) {
            FESL::Free(ref->session, 0x7073736c, ref->memGroup);
            ref->session = 0;
        }
    } else if (ref->session == 0) {
        ref->session = (ProtoSSLSession*)FESL::Alloc(0x8958, 0x7073736c, ref->memGroup);
        if (ref->session != 0) {
            memset(ref->session, 0, 0x8958);
        }
    }
    ProtoSSLSession* s = ref->session;
    if (s != 0) {
        if (DAT_00c1e740 == 0) {
            DAT_00c1e740 = NetTick();
        }
        DAT_00c1e744 += NetTick();
        DAT_00c1e748 += 1;
        int i;
        for (i = 0; i < 32; ++i) {
            DAT_00c1e74c += (&i)[i];
        }
        s->unk08 = 0;
        s->unk0c = 0;
        s->unk04 = 0;
        s->unk14 = 0;
        s->unk18 = 0;
        s->unk10 = 0;
        CryptMD5Init((CryptMD5*)s->md5);
        CryptSha1Init((CryptSha1*)s->sha1);
    }
    if (secure != 0 && s == 0) {
        return -8;
    }
    return 0;
}

// FUNCTION: 0x0044DC80
unsigned int __cdecl ProtoSSLConnect(ProtoSSLRef* ref, int secure, const char* host, unsigned int address, int port) {
    unsigned int result = ProtoSSLReset(ref, secure);
    if (result != 0) {
        return result;
    }
    ref->sock = SocketOpen(2, 1, 0);
    if (ref->sock == 0) {
        return -9;
    }
    *(unsigned short*)(ref->addr) = 2;
    *(unsigned short*)(ref->addr + 2) = 0;
    *(int*)(ref->addr + 4) = 0;
    *(int*)(ref->addr + 8) = 0;
    *(int*)(ref->addr + 12) = 0;

    if (host == 0) {
        host = "";
    }
    unsigned int i;
    for (i = 0; host[i] != '\0' && host[i] != ':' && i < sizeof(ref->hostName) - 1; ++i) {
        ref->hostName[i] = host[i];
    }
    ref->hostName[i] = '\0';

    SocketParseDottedQuad(ref->addr, ref->hostName);
    if (((((((unsigned int)ref->addr[4] << 8) | ref->addr[5]) << 8) | ref->addr[6]) << 8 | ref->addr[7]) == 0) {
        ref->addr[7] = (unsigned char)address;
        address >>= 8;
        ref->addr[6] = (unsigned char)address;
        address >>= 8;
        ref->addr[5] = (unsigned char)address;
        address >>= 8;
        ref->addr[4] = (unsigned char)address;
    }
    if (host[i] == ':') {
        ref->addr[2] = (unsigned char)(atoi(host + i + 1) >> 8);
        ref->addr[3] = (unsigned char)(atoi(host + i + 1));
    } else {
        ref->addr[2] = (unsigned char)(port >> 8);
        ref->addr[3] = (unsigned char)(port);
    }
    if (((((((unsigned int)ref->addr[4] << 8) | ref->addr[5]) << 8) | ref->addr[6]) << 8 | ref->addr[7]) == 0) {
        ref->host = SocketLookup(ref->hostName, 30000);
        ref->state = 1;
    } else {
        ref->state = 2;
    }
    return 0;
}

int __cdecl ProtoSSLDisconnect(ProtoSSLRef* ref) {
    ProtoSSLReset(ref, ref->session != 0);
    return 0;
}

void __cdecl ProtoSSLDestroy(ProtoSSLRef* ref) {
    ProtoSSLReset(ref, 0);
    FESL::Free(ref, 0x7073736c, ref->memGroup);
}

}
