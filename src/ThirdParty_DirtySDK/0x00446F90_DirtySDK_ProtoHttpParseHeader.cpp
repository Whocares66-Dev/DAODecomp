#include <string.h>
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Util.h"

namespace DirtySDK {

struct ProtoHttpRef {
    ProtoSSLRef* ssl;           // +0x00
    char pad04[0x0c];           // +0x04
    int port;                   // +0x10
    int secure;                 // +0x14
    int state;                  // +0x18
    int headCode;               // +0x1C
    unsigned int lastMod;       // +0x20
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
    int keepAliveCfg;           // +0x64
    char hdrBuf[0x400];         // +0x68
    char pad468[0x800];         // +0x468
    char host[256];             // +0xC68
    unsigned char timedOut;     // +0xD68
    unsigned char chunked;      // +0xD69
    unsigned char headOnly;     // +0xD6A
    unsigned char closeConn;    // +0xD6B
    unsigned char padD6C;       // +0xD6C
    unsigned char unkD6D;       // +0xD6D
    unsigned char unkD6E;       // +0xD6E
    unsigned char padD6F;       // +0xD6F
    unsigned char infoResp;     // +0xD70
};

// FUNCTION: 0x00446F90
static unsigned int ProtoHttpParseHeader(ProtoHttpRef* ref) {
    char* p;
    char* end;
    for (p = ref->inpBuf, end = ref->inpBuf + ref->inpLen - 3; p != end; ++p) {
        if (p[0] == '\r' && p[1] == '\n' && p[2] == '\r' && p[3] == '\n') {
            break;
        }
    }
    if (p == end) {
        return -1;
    }
    ref->headSize = (int)(p - ref->inpBuf) + 4;
    p[3] = 0;
    p[2] = 0;
    if (ref->unkD6D != 0 && strncmp(ref->inpBuf, "HTTP", 4) != 0) {
        ref->state = 7;
        return -2;
    }
    ref->unkD6E = (strncmp(ref->inpBuf, "HTTP/1.0", 8) == 0);
    p = ref->inpBuf;
    while (*p != 0 && *p > ' ') {
        ++p;
    }
    while (*p != 0 && *p <= ' ') {
        ++p;
    }
    ref->headCode = 0;
    while (*p >= '0' && *p <= '9') {
        ref->headCode = ref->headCode * 10 + (*p++ & 0xf);
    }
    ref->bodySize = -1;
    p = (char*)ds_stristr((unsigned char*)ref->inpBuf, (unsigned char*)"\nContent-Length:");
    if (p != 0) {
        for (++p; *p >= ' ' && (*p < '0' || *p > '9'); ++p) {
        }
        ref->bodySize = 0;
        while (*p >= '0' && *p <= '9') {
            ref->bodySize = ref->bodySize * 10 + (*p++ & 0xf);
        }
    }
    ref->lastMod = 0;
    p = (char*)ds_stristr((unsigned char*)ref->inpBuf, (unsigned char*)"\nLast-Modified:");
    if (p != 0) {
        ref->lastMod = ds_strtotime(p + 15);
    }
    if (ds_stristr((unsigned char*)ref->inpBuf, (unsigned char*)"\nTransfer-Encoding: chunked") != 0) {
        ref->chunked = 1;
    }
    ref->redirHdr = (char*)ds_stristr((unsigned char*)ref->inpBuf, (unsigned char*)"\nLocation:");
    if (ref->closeConn == 0) {
        ref->closeConn = (ds_stristr((unsigned char*)ref->inpBuf, (unsigned char*)"\nConnection: close") != 0);
    }
    ds_strnzcpy(ref->hdrBuf, ref->inpBuf, sizeof(ref->hdrBuf));
    ref->infoResp = (((ref->headCode / 100) * 100) == 100);
    ref->inpOff = ref->headSize;
    ref->bodyRcvd = ref->inpLen - ref->headSize;
    return 0;
}

void ProtoHttpUpdate(ProtoHttpRef* ref) {
    if (ref->state == 4 && ref->inpLen > 4) {
        if ((int)ProtoHttpParseHeader(ref) < 0) {
            return;
        }
    }
}

}
