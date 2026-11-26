#include <string.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"

namespace FESL {
void* __cdecl Alloc(unsigned int size, unsigned int tag, int group);
void __cdecl Free(void* p, unsigned int tag, int group);
}

namespace DirtySDK {

void __cdecl SocketClose(void* sock);
unsigned int __cdecl NetTick();

extern unsigned int DAT_00c1e740;
extern unsigned int DAT_00c1e744;
extern unsigned int DAT_00c1e748;
extern unsigned int DAT_00c1e74c;

struct HostentT {
    char pad0[0x0c];
    void (*freeFunc)(HostentT*);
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
    void* sock;
    HostentT* host;
    int memGroup;
    char pad0c[0x110];
    int state;
    int unk120;
    ProtoSSLSession* session;
};

static int ProtoSSLReset(ProtoSSLRef* ref, int secure) {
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

// FUNCTION: 0x0044DE00
int ProtoSSLDisconnect(ProtoSSLRef* ref) {
    ProtoSSLReset(ref, ref->session != 0);
    return 0;
}

void ProtoSSLDestroy(ProtoSSLRef* ref) {
    ProtoSSLReset(ref, 0);
    FESL::Free(ref, 0x7073736c, ref->memGroup);
}

int ProtoSSLConnect(ProtoSSLRef* ref, int secure, const char* host, unsigned int address, int port) {
    return ProtoSSLReset(ref, secure);
}

}
