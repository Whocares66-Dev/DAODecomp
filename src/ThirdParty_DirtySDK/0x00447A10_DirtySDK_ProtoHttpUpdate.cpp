#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Net.h"

namespace DirtySDK {

int __cdecl ProtoSSLSend(ProtoSSLRef* ref, const char* buffer, int length);

struct ProtoHttpRef {
    ProtoSSLRef* ssl;           // +0x00
    char pad04[0x0c];           // +0x04
    int port;                   // +0x10
    int secure;                 // +0x14
    int state;                  // +0x18
    int headCode;               // +0x1C
    int pad20;                  // +0x20
    int postSize;               // +0x24
    int headSize;               // +0x28
    int bodySize;               // +0x2C
    int pad30;                  // +0x30
    char* inpBuf;               // +0x34
    int inpMax;                 // +0x38
    int inpOff;                 // +0x3C
    int inpLen;                 // +0x40
    int bodyRcvd;               // +0x44
    int pad48;                  // +0x48
    int numRedir;               // +0x4C
    int maxRedir;               // +0x50
    char* redirHdr;             // +0x54
    unsigned int timeout;       // +0x58
    unsigned int timer;         // +0x5C
    int keepAlive;              // +0x60
    char pad64[0xC04];          // +0x64
    char host[256];             // +0xC68
    unsigned char timedOut;     // +0xD68
    unsigned char padD69;       // +0xD69
    unsigned char headOnly;     // +0xD6A
    unsigned char closeConn;    // +0xD6B
    unsigned char padD6C;       // +0xD6C
    unsigned char unkD6D;       // +0xD6D
    unsigned char unkD6E;       // +0xD6E
};

static __declspec(noinline) void ProtoHttpCloseConnection(ProtoHttpRef* ref) {
    if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) >= 0) {
        ProtoSSLDisconnect(ref->ssl);
        ref->closeConn = 0;
    }
}

static __declspec(noinline) int ProtoHttpParseHeader(ProtoHttpRef* ref) {
    char* buf = ref->inpBuf;
    char* end = buf + ref->inpLen - 3;
    char* p = buf;
    while (p != end) {
        if (p[0] == '\r' && p[1] == '\n' && p[2] == '\r' && p[3] == '\n') {
            break;
        }
        ++p;
    }
    if (p == end) {
        return -1;
    }
    ref->headSize = (int)(p - buf) + 4;
    p[3] = 0;
    p[2] = 0;
    return 0;
}

static __declspec(noinline) int ProtoHttpRequest(ProtoHttpRef* ref, const char* url, const char* data, int size, int headOnly) {
    ProtoHttpCloseConnection(ref);
    ref->headOnly = (unsigned char)(headOnly == 0);
    return ProtoSSLConnect(ref->ssl, ref->secure, url, size, ref->port);
}

static __declspec(noinline) void ProtoHttpFollowRedirect(ProtoHttpRef* ref) {
    char* hdr = ref->redirHdr;
    if (hdr == 0 || ++ref->numRedir > ref->maxRedir) {
        ref->state = 7;
        return;
    }
    while (*hdr != 0) {
        if (*hdr == ' ') {
            while (*hdr != 0 && *hdr <= ' ') {
                hdr++;
            }
            break;
        }
        hdr++;
    }
    int len = 0;
    while (hdr[len] > ' ') {
        len++;
    }
    len++;
    int off = ref->inpMax - len;
    char* base = ref->inpBuf;
    for (; len > 0; len--) {
        ref->inpBuf[ref->inpMax - len] = *hdr++;
    }
    ref->inpBuf[ref->inpMax - 1] = 0;
    ref->keepAlive = 0;
    ProtoHttpRequest(ref, base + off, 0, 0, ref->headOnly == 0);
}

static __forceinline int ProtoHttpSendData(ProtoHttpRef* ref, const char* buf, int len) {
    int res = ProtoSSLSend(ref->ssl, buf, len);
    if (res > 0) {
        ref->timer = NetTick() + ref->timeout;
    } else if (res < 0) {
        ref->state = 7;
    }
    return res;
}

static __forceinline int ProtoHttpRecvData(ProtoHttpRef* ref, char* buf, int len) {
    int res = ProtoSSLRecv(ref->ssl, buf, len);
    if (res > 0) {
        ref->timer = NetTick() + ref->timeout;
    }
    return res;
}

// FUNCTION: 0x00447A10
void __cdecl ProtoHttpUpdate(ProtoHttpRef* ref) {
    unsigned int tmpBuf[64];
    int res;

    ProtoSSLUpdate(ref->ssl);

    if (ref->state != 0 && ref->state != 6 && ref->state != 7) {
        if ((int)(NetTick() - ref->timer) >= 0) {
            ref->state = 7;
            ref->timedOut = 1;
        }
    }

    if (ref->state == 1) {
        res = ProtoSSLStat(ref->ssl, 'stat', 0, 0);
        if (res > 0) {
            ref->timer = NetTick() + ref->timeout;
            ref->state = 2;
        }
        if (res < 0) {
            ref->state = 7;
        }
    }

    if (ref->state == 2) {
        res = ProtoHttpSendData(ref, ref->inpBuf + ref->inpOff, ref->inpLen);
        if (res > 0) {
            ref->inpOff += res;
            ref->inpLen -= res;
            if (ref->inpLen == 0) {
                ref->inpOff = 0;
            }
        } else if (res < 0) {
            ref->inpLen = 0;
            ref->state = 7;
        }

        if (ref->inpLen == 0 && ref->postSize != -1) {
            ref->state = 3;
        }
    }

    if (ref->state == 3) {
        res = ProtoHttpRecvData(ref, (char*)tmpBuf, 1);
        if (res > 0) {
            ref->inpBuf[0] = ((char*)tmpBuf)[0];
            ref->inpLen = 1;
            ref->inpOff = 0;
            ref->state = 4;
        }
        if (res < 0) {
            if (ref->keepAlive > 1) {
                ProtoHttpCloseConnection(ref);
                ref->inpLen = ref->inpOff;
                ref->inpOff = 0;
                ref->keepAlive = 1;
                ProtoSSLConnect(ref->ssl, ref->secure, ref->host, 0, ref->port);
                ref->state = 1;
            } else {
                ref->inpLen = 0;
                ref->state = 7;
            }
        }
    }

    if (ref->state == 4) {
        res = ProtoHttpRecvData(ref, ref->inpBuf + ref->inpLen, ref->inpMax - ref->inpLen);
        if (res > 0) {
            ref->inpLen += res;
        }
        if (res < 0) {
            ref->state = 7;
        }
    }

    if (ref->state == 4 && ref->inpLen > 4) {
        if (ProtoHttpParseHeader(ref) < 0) {
            return;
        }
        if (ref->unkD6E == 1 && ref->bodySize == 0 && ref->bodyRcvd > 0) {
            ref->bodySize = -1;
        }
        if (ref->headOnly == 1) {
            ref->state = 6;
        } else if (ref->bodySize >= 0 && ref->bodyRcvd >= ref->bodySize) {
            ref->state = 6;
        } else {
            ref->state = 5;
        }

        if (((ref->headCode / 100) * 100) == 100) {
            ref->inpLen = 0;
            ref->inpOff = 0;
            ref->state = 4;
        } else if (((ref->headCode / 100) * 100) == 300) {
            ProtoHttpFollowRedirect(ref);
        }
    }

    while (ref->state == 5) {
        if (ref->inpLen > 0 && ref->inpOff == ref->inpLen) {
            ref->inpLen = 0;
            ref->inpOff = 0;
        }
        if (ref->inpMax - ref->inpLen <= 0) {
            break;
        }
        res = ProtoHttpRecvData(ref, ref->inpBuf + ref->inpLen, ref->inpMax - ref->inpLen);
        if (res == 0) {
            break;
        }
        if (res == -1 && (ref->bodySize == -1 || ref->bodySize == ref->bodyRcvd)) {
            ref->bodySize = ref->bodyRcvd;
            ref->closeConn = 1;
            ref->state = 6;
            break;
        }
        if (res < 0) {
            ref->state = 7;
            break;
        }
        ref->bodyRcvd += res;
        ref->inpLen += res;
        if (ref->bodySize >= 0 && ref->bodyRcvd >= ref->bodySize) {
            ref->state = 6;
            break;
        }
    }

    if (ref->state == 7) {
        if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) >= 0) {
            ProtoSSLDisconnect(ref->ssl);
            ref->closeConn = 0;
        }
    }

    if (ref->state == 6 && ref->closeConn != 0) {
        if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) >= 0) {
            ProtoSSLDisconnect(ref->ssl);
            ref->closeConn = 0;
        }
    }
}

}
