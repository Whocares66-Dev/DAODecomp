#include <string.h>
#include "DirtySDK/ProtoHttp.h"
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/Util.h"

namespace DirtySDK {

struct ProtoHttpRef {
    ProtoSSLRef* ssl;         // 0x00
    void (*customHdrCb)(ProtoHttpRef*, char*, int, const char*, int, void*); // 0x04
    void* customHdrUser;      // 0x08
    int memGroup;             // 0x0c
    int port;                 // 0x10
    int secure;               // 0x14
    int state;                // 0x18
    int hdrCode;              // 0x1c
    int headSize;             // 0x20
    int postSize;             // 0x24
    int bodySize;             // 0x28
    int bodyRcvd;             // 0x2c
    int recvSize;             // 0x30
    char* inpBuf;             // 0x34
    int inpMax;               // 0x38
    int inpOff;               // 0x3c
    int inpLen;               // 0x40
    int inpCnt;               // 0x44
    int sentSize;             // 0x48
    int numRedirect;          // 0x4c
    int maxRedirect;          // 0x50
    char* locHdr;             // 0x54
    unsigned int timeout;     // 0x58
    unsigned int deadline;    // 0x5c
    int keepAlive;            // 0x60
    int keepAliveCfg;         // 0x64
    char hdrBuf[0x400];       // 0x68
    char reqHdrBuf[0x400];    // 0x468
    char appendHdr[0x400];    // 0x868
    char host[0x100];         // 0xc68
    unsigned char chunked;    // 0xd68
    unsigned char hdrEnd;     // 0xd69
    unsigned char headOnly;   // 0xd6a
    unsigned char keepAliveOn;// 0xd6b
};

static const char s_requestNames[4][6] = { "HEAD", "GET", "POST", "PUT" };

static const char* ProtoHttpUrlParse(const char* url, char* kind, int kindSize, char* host, int hostSize, int* port) {
    int i;
    while (*url != 0 && *url <= ' ') url++;
    *kind = 0;
    const char* p = url;
    while (*p >= 'a' && *p <= 'z') p++;
    if (*p == ':' && (int)(p - url) < kindSize) {
        for (i = 0; url[i] != ':'; ++i) kind[i] = url[i];
        kind[i] = 0;
        url += i + 1;
    }
    while (*url != 0 && *url <= ' ') url++;
    if (url[0] == '/' && url[1] == '/') url += 2;
    for (i = 0; i < hostSize - 1; ++i) {
        if (*url <= ' ' || *url == '/' || *url == '?' || *url == ':') break;
        host[i] = *url++;
    }
    host[i] = 0;
    int portVal = 0;
    if (*url == ':') {
        url++;
        while (*url >= '0' && *url <= '9') portVal = portVal * 10 + (*url++ & 0xf);
    }
    *port = portVal;
    while (*url != 0 && *url <= ' ') url++;
    return url;
}

static void ProtoHttpResetRequest(ProtoHttpRef* ref) {
    memset(ref->hdrBuf, 0, sizeof(ref->hdrBuf));
    memset(ref->reqHdrBuf, 0, sizeof(ref->reqHdrBuf));
    ref->state = 0;
    ref->headSize = 0;
    ref->bodyRcvd = 0;
    ref->bodySize = 0;
    ref->recvSize = 0;
    ref->inpOff = 0;
    ref->sentSize = 0;
    ref->numRedirect = 0;
    ref->locHdr = 0;
    ref->chunked = 0;
    ref->hdrEnd = 0;
    ref->headOnly = 0;
    ref->hdrCode = -1;
}

static int ProtoHttpFormatRequestHeader(ProtoHttpRef* ref, const char* url, const char* reqName, const char* host, int port, const char* data, int size) {
    int off = ds_snzprintf(ref->inpBuf, ref->inpMax, "%s %s HTTP/1.1\r\n", reqName, url);
    off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Host: %s:%d\r\n", host, port);
    if (size == -1) {
        off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Transfer-Encoding: chunked\r\n");
    } else {
        off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Content-Length: %d\r\n", size);
    }
    if (ref->keepAlive == 0) {
        off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Connection: Close\r\n");
    }
    if (ds_stristr((unsigned char*)ref->appendHdr, (unsigned char*)"User-Agent:") == 0) {
        off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "User-Agent: ProtoHttp %d.%d/DS %d.%d.%d.%d\r\n", 1, 2, 6, 3, 6, 0);
    }
    if (ref->appendHdr[0] == 0) {
        ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Accept: */*\r\n");
    } else {
        ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "%s", ref->appendHdr);
    }
    if (ref->customHdrCb != 0) {
        ref->customHdrCb(ref, ref->inpBuf, ref->inpMax, data, size, ref->customHdrUser);
    }
    ds_strnzcat(ref->inpBuf, "\r\n", ref->inpMax);
    ref->inpLen = (int)strlen(ref->inpBuf);
    ds_strnzcpy(ref->reqHdrBuf, ref->inpBuf, sizeof(ref->reqHdrBuf));
    return 0;
}

static int ProtoHttpRequest(ProtoHttpRef* ref, const char* url, const char* data, int size, int reqType) {
    int prevState = ref->state;
    int port = 0;
    unsigned char reconnect = 0;
    int kindBuf[2];
    int hostBuf[64];
    char* kind = (char*)kindBuf;
    char* host = (char*)hostBuf;
    char dummy;

    ProtoHttpResetRequest(ref);
    url = ProtoHttpUrlParse(url, kind, 8, host, 0x100, &port);
    int secure = (ds_stricmp(kind, "https") == 0) ? 1 : 0;
    if (port == 0) port = secure ? 443 : 80;
    if (secure != ref->secure || ds_stricmp(host, ref->host) != 0 || port != ref->port) {
        ref->keepAlive = ref->keepAliveCfg;
        ds_strnzcpy(ref->host, host, sizeof(ref->host));
        ref->port = port;
        ref->secure = secure;
        reconnect = 1;
    } else if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) < 0 ||
               (prevState != 0 && prevState != 6) ||
               ProtoSSLRecv(ref->ssl, &dummy, 1) != 0) {
        reconnect = 1;
    }
    if (ProtoHttpFormatRequestHeader(ref, url, s_requestNames[reqType], host, port, data, size) < 0) return -2;
    if (data != 0 && size != 0) {
        int avail = ref->inpMax - ref->inpLen;
        if (size > avail) size = avail;
        memcpy(ref->inpBuf + ref->inpLen, data, size);
        ref->inpLen += size;
    }
    ref->headOnly = (reqType == 0);
    ref->deadline = NetTick() + ref->timeout;
    if (reconnect == 1) {
        if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) >= 0) {
            ProtoSSLDisconnect(ref->ssl);
            ref->keepAliveOn = 0;
        }
        ProtoSSLConnect(ref->ssl, secure, host, 0, ref->port);
        ref->state = 1;
    } else {
        ref->state = 2;
    }
    if (ref->keepAlive == 0) ref->keepAliveOn = 1;
    ref->keepAlive += 1;
    ProtoHttpUpdate(ref);
    return size;
}

int ProtoHttpGet(ProtoHttpRef* ref, const char* url, int head) {
    return ProtoHttpRequest(ref, url, 0, 0, head == 0);
}

int ProtoHttpPost(ProtoHttpRef* ref, const char* url, const char* data, int size, int flag) {
    if (data != 0 && size <= 0) {
        size = (int)strlen(data);
    }
    ref->postSize = size;
    return ProtoHttpRequest(ref, url, data, size, flag ? 3 : 2);
}

// FUNCTION: 0x004478A0
static void ProtoHttpFollowRedirect(ProtoHttpRef* ref) {
    char* hdr = ref->locHdr;
    if (hdr == 0) {
        ref->state = 7;
        return;
    }
    if (++ref->numRedirect > ref->maxRedirect) {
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
    char* dst = ref->inpBuf + ref->inpMax - len;
    for (; len > 0; len--) {
        ref->inpBuf[ref->inpMax - len] = *hdr++;
    }
    ref->inpBuf[ref->inpMax - 1] = 0;
    ref->keepAlive = 0;
    ProtoHttpRequest(ref, dst, 0, 0, ref->headOnly == 0);
}

void ProtoHttpUpdate(ProtoHttpRef* ref) {
    ProtoSSLUpdate(ref->ssl);
    if (ref->state == 4 && ref->inpLen > 4) {
        if (((ref->hdrCode / 100) * 100) == 300) {
            ProtoHttpFollowRedirect(ref);
        }
    }
}

}
