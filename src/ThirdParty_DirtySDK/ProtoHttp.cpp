// TOOLCHAIN: rtm
#include "DirtySDK/Util.h"
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/ProtoHttpState.h"
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/ProtoHttp.h"
#include <string.h>
#include <stdlib.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <stddef.h>

namespace DirtySDK
{
unsigned int ds_strtotime(const char *);
static const char s_requestNames[4][6] = {"HEAD", "GET", "POST", "PUT"};

unsigned char *TagFieldReserve(unsigned int, unsigned int, unsigned int, unsigned int);

extern const unsigned char g_hexDigitChars[16];

extern int g_tagFieldSeparatorEnabled;

extern unsigned char g_tagFieldSeparator;

int __cdecl ds_stricmp(const char *a, const char *b);

char *__cdecl ds_strnzcpy(char *dest, const char *source, unsigned int count);

} // namespace DirtySDK

namespace DirtySDK
{
int ds_snzprintf(char *, int, const char *, ...);
}

// The first 256 entries classify input bytes. The hex digits follow them.
char g_protoHttpRequestNames[272] = {
    48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
    48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 64, 65, 66, 67, 68, 69, 70, 71,
    72, 73, 48, 48, 48, 48, 48, 48, 48, 74, 75, 76, 77, 78, 79, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49,
    49, 49, 49, 49, 49, 49, 49, 48, 48, 48, 48, 48, 48, 74, 75, 76, 77, 78, 79, 49, 49, 49, 49, 49, 49, 49, 49, 49,
    49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
    48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
    48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
    48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
    48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
    48, 48, 48, 48, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 65, 66, 67, 68, 69, 70};

namespace DirtySDK
{
char *ds_strnzcpy(char *, const char *, size_t);
}

namespace DirtySDK
{
static __forceinline int ProtoHttpSendData(ProtoHttpRef *ref, const char *buf, int len)
{
    int res = ProtoSSLSend(ref->ssl, buf, len);
    if (res > 0)
    {
        ref->deadline = NetTick() + ref->timeout;
    }
    else if (res < 0)
    {
        ref->state = 7;
    }
    return res;
}

static __forceinline int ProtoHttpRecvData(ProtoHttpRef *ref, char *buf, int len)
{
    int res = ProtoSSLRecv(ref->ssl, buf, len);
    if (res > 0)
    {
        ref->deadline = NetTick() + ref->timeout;
    }
    return res;
}

// FUNCTION: 0x00446A30
static const char *ProtoHttpUrlParse(const char *url, char *scheme, int schemeSize, char *host, int hostSize, int *port)
{
    while (*url != '\0' && *url <= ' ')
    {
        url++;
    }
    *scheme = '\0';
    const char *s;
    for (s = url; *s >= 'a' && *s <= 'z'; s++)
        ;
    if (*s == ':' && (s - url) < schemeSize)
    {
        int i;
        for (i = 0; url[i] != ':'; i++)
        {
            scheme[i] = url[i];
        }
        url += i + 1;
        scheme[i] = '\0';
    }
    while (*url != '\0' && *url <= ' ')
    {
        url++;
    }
    if (url[0] == '/' && url[1] == '/')
    {
        url += 2;
    }
    int i;
    for (i = 0; i < hostSize - 1; i++)
    {
        if (*url <= ' ' || *url == '/' || *url == '?' || *url == ':')
        {
            break;
        }
        host[i] = *url++;
    }
    host[i] = '\0';
    int p = 0;
    if (*url == ':')
    {
        for (url++; *url >= '0' && *url <= '9'; url++)
        {
            p = (p * 10) + (*url & 0xf);
        }
    }
    *port = p;
    while (*url != '\0' && *url <= ' ')
    {
        url++;
    }
    return url;
}

// FUNCTION: 0x00446B60
static void ProtoHttpCloseConnection(ProtoHttpRef *ref)
{
    if (ProtoSSLStat(ref->ssl, 0x73746174, 0, 0) >= 0)
    {
        ProtoSSLDisconnect(ref->ssl);
        ref->closeConn = 0;
    }
}

// FUNCTION: 0x00446B90
static void ProtoHttpResetRequest(ProtoHttpRef *ref)
{
    memset(ref->hdrBuf, 0, sizeof(ref->hdrBuf));
    memset(ref->reqHdrBuf, 0, sizeof(ref->reqHdrBuf));
    ref->state = 0;
    ref->lastModified = 0;
    ref->bodySize = 0;
    ref->headSize = 0;
    ref->recvSize = 0;
    ref->inpOff = 0;
    ref->chunkLen = 0;
    ref->numRedirect = 0;
    ref->locHdr = 0;
    ref->timedOut = 0;
    ref->chunked = 0;
    ref->headOnly = 0;
    ref->hdrCode = -1;
}

// FUNCTION: 0x00446BF0
static int ProtoHttpFormatRequestHeader(ProtoHttpRef *ref, const char *url, const char *host, int port,
                                        const char *reqName, const char *data, int size)
{
    int off = ds_snzprintf(ref->inpBuf, ref->inpMax, "%s %s HTTP/1.1\r\n", reqName, url);
    off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Host: %s:%d\r\n", host, port);
    if (size != -1)
    {
        off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Content-Length: %d\r\n", size);
    }
    else
    {
        off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Transfer-Encoding: chunked\r\n");
    }
    if (ref->keepAlive == 0)
    {
        off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Connection: Close\r\n");
    }
    if (ds_stristr((unsigned char *)ref->appendHdr, (unsigned char *)"User-Agent:") == 0)
    {
        off += ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "User-Agent: ProtoHttp %d.%d/DS %d.%d.%d.%d\r\n", 1,
                            2, 6, 3, 6, 0);
    }
    if (ref->appendHdr[0] == 0)
    {
        ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "Accept: */*\r\n");
    }
    else
    {
        ds_snzprintf(ref->inpBuf + off, ref->inpMax - off, "%s", ref->appendHdr);
    }
    if (ref->customHdrCb != 0)
    {
        ref->customHdrCb(ref, ref->inpBuf, ref->inpMax, data, size, ref->customHdrUser);
    }
    int len = ds_strnzcat(ref->inpBuf, "\r\n", ref->inpMax);
    ds_strnzcpy(ref->reqHdrBuf, ref->inpBuf, sizeof(ref->reqHdrBuf));
    ref->inpLen = len;
    return 0;
}

// FUNCTION: 0x00446D60
static int ProtoHttpRequest(ProtoHttpRef *ref, const char *url, const char *data, int size, int reqType)
{
    int port = 0;
    int prevState = ref->state;
    unsigned char reconnect = 0;
    int kindBuf[2];
    int hostBuf[64];
    char *kind = (char *)kindBuf;
    char *host = (char *)hostBuf;
    char dummy;

    ProtoHttpResetRequest(ref);
    url = ProtoHttpUrlParse(url, kind, 8, host, 0x100, &port);
    int secure = (ds_stricmp(kind, "https") == 0) ? 1 : 0;
    if (port == 0)
    {
        port = secure ? 443 : 80;
    }
    if (secure != ref->secure || ds_stricmp(host, ref->host) != 0 || port != ref->port)
    {
        ref->keepAlive = ref->keepAliveCfg;
        ds_strnzcpy(ref->host, host, sizeof(ref->host));
        ref->port = port;
        ref->secure = secure;
        reconnect = 1;
    }
    if (reconnect == 0)
    {
        if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) < 0)
        {
            reconnect = 1;
        }
        else if (prevState != 0 && prevState != 6)
        {
            reconnect = 1;
        }
        else
        {
            int res = ProtoSSLRecv(ref->ssl, &dummy, 1);
            if (res > 0)
            {
                reconnect = 1;
            }
            else if (res < 0)
            {
                reconnect = 1;
            }
        }
    }

    if (ProtoHttpFormatRequestHeader(ref, url, host, port, s_requestNames[reqType], data, size) < 0)
    {
        return -2;
    }
    if (data != 0 && size != 0)
    {
        int avail = ref->inpMax - ref->inpLen;
        if (size > avail)
        {
            size = avail;
        }
        memcpy(ref->inpBuf + ref->inpLen, data, size);
        ref->inpLen += size;
    }
    ref->headOnly = (reqType == 0);
    ref->deadline = NetTick() + ref->timeout;
    if (reconnect == 1)
    {
        if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) >= 0)
        {
            ProtoSSLDisconnect(ref->ssl);
            ref->closeConn = 0;
        }
        ProtoSSLConnect(ref->ssl, secure, host, 0, ref->port);
        ref->state = 1;
    }
    else
    {
        ref->state = 2;
    }
    if (ref->keepAlive == 0)
    {
        ref->closeConn = 1;
    }
    ref->keepAlive += 1;
    ProtoHttpUpdate(ref);
    return size;
}

// FUNCTION: 0x00446F90
static unsigned int ProtoHttpParseHeader(ProtoHttpRef *ref)
{
    char *p;
    char *end;
    for (p = ref->inpBuf, end = ref->inpBuf + ref->inpLen - 3; p != end; ++p)
    {
        if (p[0] == '\r' && p[1] == '\n' && p[2] == '\r' && p[3] == '\n')
        {
            break;
        }
    }
    if (p == end)
    {
        return -1;
    }
    ref->headSize = (int)(p - ref->inpBuf) + 4;
    p[3] = 0;
    p[2] = 0;
    if (ref->version != 0 && strncmp(ref->inpBuf, "HTTP", 4) != 0)
    {
        ref->state = 7;
        return -2;
    }
    ref->isHttp10 = (strncmp(ref->inpBuf, "HTTP/1.0", 8) == 0);
    p = ref->inpBuf;
    while (*p != 0 && *p > ' ')
    {
        ++p;
    }
    while (*p != 0 && *p <= ' ')
    {
        ++p;
    }
    ref->hdrCode = 0;
    while (*p >= '0' && *p <= '9')
    {
        ref->hdrCode = ref->hdrCode * 10 + (*p++ & 0xf);
    }
    ref->bodySize = -1;
    p = (char *)ds_stristr((unsigned char *)ref->inpBuf, (unsigned char *)"\nContent-Length:");
    if (p != 0)
    {
        for (++p; *p >= ' ' && (*p < '0' || *p > '9'); ++p)
        {
        }
        ref->bodySize = 0;
        while (*p >= '0' && *p <= '9')
        {
            ref->bodySize = ref->bodySize * 10 + (*p++ & 0xf);
        }
    }
    ref->lastModified = 0;
    p = (char *)ds_stristr((unsigned char *)ref->inpBuf, (unsigned char *)"\nLast-Modified:");
    if (p != 0)
    {
        ref->lastModified = ds_strtotime(p + 15);
    }
    if (ds_stristr((unsigned char *)ref->inpBuf, (unsigned char *)"\nTransfer-Encoding: chunked") != 0)
    {
        ref->chunked = 1;
    }
    ref->locHdr = (char *)ds_stristr((unsigned char *)ref->inpBuf, (unsigned char *)"\nLocation:");
    if (ref->closeConn == 0)
    {
        ref->closeConn = (ds_stristr((unsigned char *)ref->inpBuf, (unsigned char *)"\nConnection: close") != 0);
    }
    ds_strnzcpy(ref->hdrBuf, ref->inpBuf, sizeof(ref->hdrBuf));
    ref->infoResp = (((ref->hdrCode / 100) * 100) == 100);
    ref->inpOff = ref->headSize;
    ref->bodyRcvd = ref->inpLen - ref->headSize;
    return 0;
}

// FUNCTION: 0x004471C0
static int ProtoHttpNextChunk(ProtoHttpRef *ref, int maxLen)
{
    if (ref->inpLen == ref->inpOff)
    {
        return 0;
    }
    if (ref->chunkLen == 0)
    {
        char *start = ref->inpBuf + ref->inpOff;
        char *end = ref->inpBuf + ref->inpLen - 1;
        char *p;
        for (p = start; p < end; ++p)
        {
            if (p[0] == '\r' && p[1] == '\n')
            {
                break;
            }
        }
        if (p == end)
        {
            return 0;
        }
        ref->chunkLen = strtol(start, 0, 16);
        if (ref->chunkLen == 0)
        {
            ref->inpOff = ref->inpLen;
            return 0;
        }
        ref->inpOff += (int)(p - start) + 2;
    }
    int avail = ref->inpLen - ref->inpOff;
    if (avail > maxLen)
    {
        avail = maxLen;
    }
    if (avail >= ref->chunkLen)
    {
        if (avail >= ref->chunkLen + 2)
        {
            avail = ref->chunkLen;
            ref->chunkLen = 0;
        }
        else
        {
            if (ref->inpLen != ref->inpMax)
            {
                return 0;
            }
            avail /= 2;
            ref->compact = 1;
            ref->chunkLen -= avail;
        }
    }
    else
    {
        ref->chunkLen -= avail;
    }
    return avail;
}

// FUNCTION: 0x00447270
static int ProtoHttpAppendChunk(ProtoHttpRef *ref, const char *data, int size)
{
    char *inpBuf = ref->inpBuf + ref->inpLen;
    int inpMax = ref->inpMax - ref->inpLen;
    int sendSize, sentSize;

    inpMax = ref->inpMax - ref->inpLen;

    if ((sendSize = size) > 0)
    {
        if (sendSize > (inpMax - (6 + 2 + 2 + 1 + 2 + 2)))
        {
            sendSize = (inpMax - (6 + 2 + 2 + 1 + 2 + 2));
        }
        if (sendSize <= 0)
        {
            memmove(ref->inpBuf, ref->inpBuf + ref->inpOff, ref->inpLen - ref->inpOff);
            ref->inpLen -= ref->inpOff;
            ref->inpOff = 0;
            return ProtoHttpAppendChunk(ref, data, size);
        }
    }
    else
    {
        ref->postSize = 0;
    }

    sentSize = ds_snzprintf(inpBuf, inpMax, "%x\r\n", sendSize);
    if (sendSize > 0)
    {
        memcpy(inpBuf + sentSize, data, sendSize);
        sentSize += sendSize;
    }
    sentSize += ds_snzprintf(inpBuf + sentSize, inpMax, "\r\n");
    ref->inpLen += sentSize;
    return sendSize;
}

// FUNCTION: 0x00447330
void ProtoHttpDestroy(ProtoHttpRef *ref)
{
    ProtoSSLRef *ssl = ref->ssl;
    if (ssl != 0)
    {
        ProtoSSLDestroy(ssl);
    }
    char *recv = ref->inpBuf;
    if (recv != 0)
    {
        FESL::Free((void *)recv, 0x70687470, ref->memGroup);
    }
    FESL::Free(ref, 0x70687470, ref->memGroup);
}

// FUNCTION: 0x00447380
int ProtoHttpGet(ProtoHttpRef *ref, const char *url, int head)
{
    return ProtoHttpRequest(ref, url, 0, 0, head == 0);
}

// FUNCTION: 0x004473A0
int ProtoHttpPost(ProtoHttpRef *ref, const char *url, const char *data, int size, int flag)
{
    if (data != 0 && size <= 0)
    {
        size = (int)strlen(data);
    }
    ref->postSize = size;
    return ProtoHttpRequest(ref, url, data, size, flag ? 3 : 2);
}

// FUNCTION: 0x004473F0
int ProtoHttpSend(ProtoHttpRef *ref, const char *data, int size)
{
    if (ref->postSize >= 0 || ref->state != 2)
    {
        if (ref->state < 3)
            return 0;
        if (ref->state != 3)
            return -1;
    }
    if (size > ref->inpMax)
        size = ref->inpMax;
    if (ref->postSize < 0)
        return ProtoHttpAppendChunk(ref, data, size);
    int result = ProtoSSLSend(ref->ssl, data, size);
    if (result > 0)
        ref->deadline = NetTick() + ref->timeout;
    else if (result < 0)
        ref->state = 7;
    return result;
}

// FUNCTION: 0x00447470
void ProtoHttpAbort(ProtoHttpRef *http)
{
    int status = ProtoSSLStat(http->ssl, 0x73746174, 0, 0);
    if (status >= 0)
    {
        ProtoSSLDisconnect(http->ssl);
        http->closeConn = false;
    }
    ProtoHttpResetRequest(http);
    _ReadWriteBarrier();
}

// FUNCTION: 0x004474B0
int ProtoHttpControl(ProtoHttpRef *ref, int select, int value, int value2, const char *ptr)
{
    if (select == 'apnd')
    {
        ds_strnzcpy(ref->appendHdr, ptr, 0x400);
        return 0;
    }
    if (select == 'disc')
    {
        if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) >= 0)
        {
            ProtoSSLDisconnect(ref->ssl);
            ref->closeConn = 0;
        }
        return 0;
    }
    if (select == 'hver')
    {
        ref->version = (unsigned char)value;
    }
    else if (select == 'keep')
    {
        ref->keepAliveCfg = value;
        ref->keepAlive = value;
        return 0;
    }
    else if (select == 'rmax')
    {
        ref->maxRedirect = value;
        return 0;
    }
    else if (select == 'spam')
    {
        ref->verbosity = (unsigned char)value;
        return 0;
    }
    else if (select == 'time')
    {
        ref->timeout = value;
        return 0;
    }
    return -1;
}

// FUNCTION: 0x00447590
int ProtoHttpStatus(ProtoHttpRef *ref, int select, char *buffer, int length)
{
    if (select == 'sque')
    {
        if (ref->ssl)
            return ProtoSSLStat(ref->ssl, 'sque', 0, 0);
        return -1;
    }
    if (select == 'host')
    {
        ds_strnzcpy(buffer, ref->host, length);
        return 0;
    }
    if (select == 'rtxt')
    {
        ds_strnzcpy(buffer, ref->reqHdrBuf, length);
        return 0;
    }
    if (select == 'done')
    {
        if (ref->state == 7)
            return -1;
        return ref->state == 6;
    }
    if (select == 'data')
    {
        if (ref->state == 7)
            return -1;
        if (ref->state != 5 && ref->state != 6)
            return 0;
        return ref->inpLen;
    }
    if (select == 'code')
        return ref->hdrCode;
    if (select == 'time')
        return ref->timedOut;
    if (select == 'info')
    {
        if (ref->infoResp)
        {
            if (buffer)
                ds_strnzcpy(buffer, ref->hdrBuf, length);
            ref->infoResp = 0;
            return ref->hdrCode;
        }
        return 0;
    }
    if (ref->state == 7)
        return -1;
    if (ref->state != 5 && ref->state != 6)
        return -2;
    if (select == 'head')
        return ref->headSize;
    if (select == 'body')
        return ref->bodySize;
    if (select == 'date')
        return ref->lastModified;
    if (select == 'htxt')
    {
        ds_strnzcpy(buffer, ref->hdrBuf, length);
        return 0;
    }
    return -1;
}

// FUNCTION: 0x00447730
int ProtoHttpUrlEncodeIntParm(char *dst, int size, const char *name, int value)
{
    int storage[8];
    char *buf = (char *)storage;
    ds_snzprintf(buf, 32, "%d", value);
    const char *p = buf;
    --size;
    while (*dst && size > 0)
    {
        ++dst;
        const char *p = buf;
        --size;
    }
    while (*name && size > 0)
    {
        *dst++ = *name++;
        const char *p = buf;
        --size;
    }
    while (*p && size > 0)
    {
        *dst++ = *p++;
        const char *p = buf;
        --size;
    }
    *dst = 0;
    return 0;
}

// FUNCTION: 0x004477C0
int ProtoHttpUrlEncodeStrParm(char *dst, int size, const char *prefix, const char *value)
{
    --size;
    while (*dst && size > 0)
    {
        ++dst;
        --size;
    }
    while (*prefix && size > 0)
    {
        *dst++ = *prefix++;
        --size;
    }

    while (*value && size > 2)
    {
        char raw = *value++;
        if (g_protoHttpRequestNames[(unsigned char)raw] == '0')
        {
            unsigned int ch = raw & 0xff;
            *dst++ = '%';
            *dst++ = g_protoHttpRequestNames[256 + (ch >> 4)];
            *dst++ = g_protoHttpRequestNames[256 + (ch & 0x0f)];
            size -= 3;
        }
        else
        {
            *dst++ = raw;
            --size;
        }
    }

    while (*value && size > 0 && g_protoHttpRequestNames[(unsigned char)*value] != '0')
    {
        *dst++ = *value++;
        --size;
    }
    *dst = '\0';
    return 0;
}

// FUNCTION: 0x004478A0
static void ProtoHttpFollowRedirect(ProtoHttpRef *ref)
{
    char *hdr = ref->locHdr;
    if (hdr == 0)
    {
        ref->state = 7;
        return;
    }
    if (++ref->numRedirect > ref->maxRedirect)
    {
        ref->state = 7;
        return;
    }
    while (*hdr != 0)
    {
        if (*hdr == ' ')
        {
            while (*hdr != 0 && *hdr <= ' ')
            {
                hdr++;
            }
            break;
        }
        hdr++;
    }
    int len = 0;
    while (hdr[len] > ' ')
    {
        len++;
    }
    len++;
    char *dst = ref->inpBuf + ref->inpMax - len;
    for (; len > 0; len--)
    {
        ref->inpBuf[ref->inpMax - len] = *hdr++;
    }
    ref->inpBuf[ref->inpMax - 1] = 0;
    ref->keepAlive = 0;
    ProtoHttpRequest(ref, dst, 0, 0, ref->headOnly == 0);
}

// FUNCTION: 0x00447960
ProtoHttpRef *ProtoHttpCreate(int size)
{
    int group = DirtyMemGroupQuery();
    if (size < 0x1000)
        size = 0x1000;
    ProtoHttpRef *p = (ProtoHttpRef *)FESL::Alloc(0xd74, 0x70687470, group);
    if (!p)
        goto fail;
    memset(p, 0, 0xd74);
    p->ssl = ProtoSSLCreate();
    if (!p->ssl)
    {
        ProtoHttpDestroy(p);
        p = 0;
        return p;
    }
    p->inpBuf = (char *)FESL::Alloc(size, 0x70687470, group);
    if (!p->inpBuf)
    {
        ProtoHttpDestroy(p);
        p = 0;
        return p;
    }
    p->memGroup = group;
    p->version = 1;
    p->verbosity = 1;
    p->inpMax = size;
    p->state = 0;
    p->timeout = 30000;
    p->maxRedirect = 3;
    return p;
destroy:
    ProtoHttpDestroy(p);
fail:
    return 0;
}

// FUNCTION: 0x00447A10
void __cdecl ProtoHttpUpdate(ProtoHttpRef *ref)
{
    unsigned int tmpBuf[64];
    int res;

    ProtoSSLUpdate(ref->ssl);

    if (ref->state != 0 && ref->state != 6 && ref->state != 7)
    {
        if ((int)(NetTick() - ref->deadline) >= 0)
        {
            ref->state = 7;
            ref->timedOut = 1;
        }
    }

    if (ref->state == 1)
    {
        res = ProtoSSLStat(ref->ssl, 'stat', 0, 0);
        if (res > 0)
        {
            ref->deadline = NetTick() + ref->timeout;
            ref->state = 2;
        }
        if (res < 0)
        {
            ref->state = 7;
        }
    }

    if (ref->state == 2)
    {
        res = ProtoHttpSendData(ref, ref->inpBuf + ref->inpOff, ref->inpLen);
        if (res > 0)
        {
            ref->inpOff += res;
            ref->inpLen -= res;
            if (ref->inpLen == 0)
            {
                ref->inpOff = 0;
            }
        }
        else if (res < 0)
        {
            ref->inpLen = 0;
            ref->state = 7;
        }

        if (ref->inpLen == 0 && ref->postSize != -1)
        {
            ref->state = 3;
        }
    }

    if (ref->state == 3)
    {
        res = ProtoHttpRecvData(ref, (char *)tmpBuf, 1);
        if (res > 0)
        {
            ref->inpBuf[0] = ((char *)tmpBuf)[0];
            ref->inpLen = 1;
            ref->inpOff = 0;
            ref->state = 4;
        }
        if (res < 0)
        {
            if (ref->keepAlive > 1)
            {
                ProtoHttpCloseConnection(ref);
                ref->inpLen = ref->inpOff;
                ref->inpOff = 0;
                ref->keepAlive = 1;
                ProtoSSLConnect(ref->ssl, ref->secure, ref->host, 0, ref->port);
                ref->state = 1;
            }
            else
            {
                ref->inpLen = 0;
                ref->state = 7;
            }
        }
    }

    if (ref->state == 4)
    {
        res = ProtoHttpRecvData(ref, ref->inpBuf + ref->inpLen, ref->inpMax - ref->inpLen);
        if (res > 0)
        {
            ref->inpLen += res;
        }
        if (res < 0)
        {
            ref->state = 7;
        }
    }

    if (ref->state == 4 && ref->inpLen > 4)
    {
        if ((int)ProtoHttpParseHeader(ref) < 0)
        {
            return;
        }
        if (ref->isHttp10 == 1 && ref->bodySize == 0 && ref->bodyRcvd > 0)
        {
            ref->bodySize = -1;
        }
        if (ref->headOnly == 1)
        {
            ref->state = 6;
        }
        else if (ref->bodySize >= 0 && ref->bodyRcvd >= ref->bodySize)
        {
            ref->state = 6;
        }
        else
        {
            ref->state = 5;
        }

        if (((ref->hdrCode / 100) * 100) == 100)
        {
            ref->inpLen = 0;
            ref->inpOff = 0;
            ref->state = 4;
        }
        else if (((ref->hdrCode / 100) * 100) == 300)
        {
            ProtoHttpFollowRedirect(ref);
        }
    }

    while (ref->state == 5)
    {
        if (ref->inpLen > 0 && ref->inpOff == ref->inpLen)
        {
            ref->inpLen = 0;
            ref->inpOff = 0;
        }
        if (ref->inpMax - ref->inpLen <= 0)
        {
            break;
        }
        res = ProtoHttpRecvData(ref, ref->inpBuf + ref->inpLen, ref->inpMax - ref->inpLen);
        if (res == 0)
        {
            break;
        }
        if (res == -1 && (ref->bodySize == -1 || ref->bodySize == ref->bodyRcvd))
        {
            ref->bodySize = ref->bodyRcvd;
            ref->closeConn = 1;
            ref->state = 6;
            break;
        }
        if (res < 0)
        {
            ref->state = 7;
            break;
        }
        ref->bodyRcvd += res;
        ref->inpLen += res;
        if (ref->bodySize >= 0 && ref->bodyRcvd >= ref->bodySize)
        {
            ref->state = 6;
            break;
        }
    }

    if (ref->state == 7)
    {
        if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) >= 0)
        {
            ProtoSSLDisconnect(ref->ssl);
            ref->closeConn = 0;
        }
    }

    if (ref->state == 6 && ref->closeConn != 0)
    {
        if (ProtoSSLStat(ref->ssl, 'stat', 0, 0) >= 0)
        {
            ProtoSSLDisconnect(ref->ssl);
            ref->closeConn = 0;
        }
    }
}

// FUNCTION: 0x00447DA0
int ProtoHttpRecv(ProtoHttpRef *ref, void *out, int min, int max)
{
    if (ref->state == 7)
        return -2;
    if (ref->state != 5 && ref->state != 6)
        return -3;
    if (ref->headOnly == 1)
        return -4;
    if (max < 1)
        return 0;
    if (min < 1)
        min = 1;
    if (max < min)
        max = min;
    if (min > ref->inpMax)
        min = ref->inpMax;
    if (max > ref->inpMax)
        max = ref->inpMax;
    if (min > ref->inpMax - ref->inpOff || ref->compact == 1)
    {
        memmove(ref->inpBuf, ref->inpBuf + ref->inpOff, ref->inpLen - ref->inpOff);
        ref->inpLen -= ref->inpOff;
        ref->inpOff = 0;
        ref->compact = 0;
        ProtoHttpUpdate(ref);
    }
    int count;
    if (ref->chunked == 1)
        count = ProtoHttpNextChunk(ref, max);
    else
    {
        count = ref->inpLen - ref->inpOff;
        if (count > max)
            count = max;
    }
    if (count == 0 && ref->state == 6)
        return -1;
    if (count < min && ref->bodyRcvd != ref->bodySize)
        return 0;
    if (out)
        memcpy(out, ref->inpBuf + ref->inpOff, count);
    ref->inpOff += count;
    if (ref->chunked == 1 && ref->chunkLen == 0)
        ref->inpOff += 2;
    return count;
}

// Reads the whole response into a buffer through ProtoHttpRecv and
// NUL-terminates it; -5 when the buffer is full.
// FUNCTION: 0x00447ED0
int ProtoHttpRecvAll(ProtoHttpRef *ref, char *buf, int bufSize)
{
    int r;
    int last = bufSize + -1;
    while ((r = ProtoHttpRecv(ref, buf + ref->recvSize, 1, last - ref->recvSize)) > 0)
    {
        ref->recvSize += r;
        if (ref->recvSize == last)
            return -5;
    }
    if (r == -1)
    {
        buf[ref->recvSize] = 0;
        return ref->recvSize;
    }
    if (r >= 0 || r == -3)
        r = 0;
    return r;
}
} // namespace DirtySDK
