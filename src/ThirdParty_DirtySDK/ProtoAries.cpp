// TOOLCHAIN: rtm
// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT
#include <winsock2.h>
#include "DirtySDK/ProtoAries.h"
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/ProtoAriesSecure.h"
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/Util.h"
#include <string.h>
#include <stddef.h>

namespace DirtySDK
{
struct ProtoAriesRef
{
    ProtoSSLRef *ssl;
    int memGroup;
    sockaddr_in peer;
    int ladr;
    int lprt;
    char name[64];
    int state;
    unsigned int nextKeepAlive;
    int recvMax;
    int sendLen;
    int sendOff;
    int sendMax;
    unsigned char *sendBuf;
    int recvLen;
    int received;
    unsigned char *recvBuf;
    unsigned char recvHdr[12];
    short secure;
    short sendTicket;
    unsigned int key[21];
    ProtoAriesSecureState secureState;
    unsigned char buffers[4];
};
} // namespace DirtySDK

namespace DirtySDK
{
// FUNCTION: 0x00446010
static int ProtoAriesCompactSendBuffer(ProtoAriesRef *ref, int needed)
{
    int off = 0;
    if (ref->sendLen == 0)
    {
        ref->sendOff = 0;
        return ref->sendMax;
    }
    int msgLen = 0;
    for (off = 0; off < ref->sendOff; off += msgLen)
    {
        unsigned char *p = ref->sendBuf + off;
        msgLen = (p[8] << 24) | (p[9] << 16) | (p[10] << 8) | p[11];
    }
    if (off > ref->sendOff)
    {
        off -= msgLen;
    }
    if (off > 0)
    {
        memcpy(ref->sendBuf, ref->sendBuf + off, ref->sendLen - off);
        ref->sendLen -= off;
        ref->sendOff -= off;
    }
    int avail = ref->sendMax - ref->sendLen;
    if (needed > avail)
    {
        avail = -1;
    }
    return avail;
}

// FUNCTION: 0x00446090
ProtoAriesRef *ProtoAriesCreate(int size)
{
    int group = DirtyMemGroupQuery();
    ProtoAriesRef *ref = (ProtoAriesRef *)FESL::Alloc(size * 2 + sizeof(ProtoAriesRef), 0x70617269, group);
    if (!ref)
        return 0;
    memset(ref, 0, sizeof(*ref));
    ref->recvMax = size;
    ref->recvBuf = ref->buffers;
    ref->sendMax = size;
    ref->memGroup = group;
    ref->sendBuf = ref->buffers + size;
    ref->ssl = 0;
    ref->state = 0;
    ref->sendTicket = 0;
    return ref;
}

// FUNCTION: 0x00446110
void ProtoAriesDestroy(ProtoAriesRef *state)
{
    if (state->ssl != 0)
    {
        ProtoSSLDestroy(state->ssl);
    }
    FESL::Free(state, 0x70617269, state->memGroup);
}

// FUNCTION: 0x00446140
int ProtoAriesStatus(ProtoAriesRef *ref, int select, void *buffer, int length)
{
    if (select == 'addr')
        return SocketNtohl(ref->peer.sin_addr.s_addr);
    if (select == 'cryp')
        return ref->secureState.enabled;
    if (select == 'ibuf')
    {
        if (ref->recvBuf)
            return ref->recvLen - ref->received;
        return 0;
    }
    if (select == 'ladr')
        return ref->ladr;
    if (select == 'lprt')
        return ref->lprt;
    if (select == 'obuf')
        return ref->sendLen - ref->sendOff;
    if (select == 'port')
        return SocketNtohs(ref->peer.sin_port);
    if (select == 'secu')
        return ref->secure;
    if (select == 'stat')
        return ref->state;
    if (ref->ssl)
        return ProtoSSLStat(ref->ssl, select, buffer, length);
    return -1;
}

// FUNCTION: 0x00446220
int ProtoAriesClose(ProtoAriesRef *param)
{
    if (param->ssl != 0)
    {
        ProtoSSLDestroy(param->ssl);
        param->ssl = 0;
    }
    param->sendLen = 0;
    param->sendOff = 0;
    param->state = 4;
    return 0;
}

// FUNCTION: 0x00446260
void ProtoAriesSecure(ProtoAriesRef *proto, int value)
{
    proto->secure = value == 1;
}

static inline void WriteBE32(unsigned char *p, unsigned int v)
{
    p[3] = v & 0xff;
    p[2] = (v >> 8) & 0xff;
    p[1] = (v >> 16) & 0xff;
    p[0] = v >> 24;
}

static __forceinline void WriteHeader12(unsigned char *p, unsigned int type, unsigned int stat)
{
    const unsigned char statusLow = stat & 0xff;
    const unsigned char statusHigh = stat >> 24;
    const unsigned char statusMidHigh = (stat >> 16) & 0xff;
    const unsigned char statusMidLow = (stat >> 8) & 0xff;
    WriteBE32(p, type);
    p[7] = statusLow;
    p[6] = statusMidLow;
    p[5] = statusMidHigh;
    p[4] = statusHigh;
    p[10] = 0;
    p[9] = 0;
    p[8] = 0;
    p[11] = 12;
}

// FUNCTION: 0x00446280
void __cdecl ProtoAriesUpdate(ProtoAriesRef *ref)
{
    int res;
    sockaddr_in addr;

    if (ref->state == 3 && ref->ssl == 0)
    {
        unsigned char *p = ref->recvBuf;
        ref->recvLen = 12;
        ref->received = 12;
        WriteHeader12(p, 0xffffffff, 0xfefefefe);
        ref->state = 4;
    }

    if (ref->state == 4 && ref->sendLen > 0)
    {
        ref->state = 2;
        ref->nextKeepAlive = 0;
    }

    if (ref->state == 1)
    {
        res = sizeof(addr);
        ProtoSSLRef *ssl = ProtoSSLAccept(ref->ssl, 0, &addr, &res);
        if (ssl == 0)
        {
            return;
        }
        ProtoSSLDestroy(ref->ssl);
        ref->ssl = ssl;
        ref->state = 3;
        ref->sendOff = 0;
        ref->recvLen = 12;
        ref->received = 12;
        unsigned char *p = ref->recvBuf;
        WriteHeader12(p, 0xffffffff, 0xffffffff);
    }

    if (ref->state == 2)
    {
        if (NetTick() > ref->nextKeepAlive)
        {
            if (ref->ssl != 0)
            {
                ProtoSSLDestroy(ref->ssl);
            }
            DirtyMemGroupEnter(ref->memGroup);
            ref->ssl = ProtoSSLCreate();
            DirtyMemGroupLeave();
            if (ref->ssl == 0)
            {
                return;
            }
            if (ProtoSSLConnect(ref->ssl, ref->secure != 0, ref->name, SocketNtohl(ref->peer.sin_addr.s_addr),
                                SocketNtohs(ref->peer.sin_port)) < 0)
            {
                return;
            }
            ref->nextKeepAlive = NetTick() + 30000;
            ProtoAriesSecureInit(&ref->secureState, 0);
        }

        if (ref->ssl == 0)
        {
            return;
        }

        ProtoSSLUpdate(ref->ssl);
        int stat = ProtoSSLStat(ref->ssl, 'stat', 0, 0);
        if (stat < 0)
        {
            ProtoAriesClose(ref);
            return;
        }
        if (stat == 0)
        {
            return;
        }

        if (ref->peer.sin_addr.s_addr == 0)
        {
            ProtoSSLStat(ref->ssl, 'peer', &ref->peer, sizeof(ref->peer));
        }
        if (ProtoSSLStat(ref->ssl, 'bind', &addr, sizeof(addr)) == 0)
        {
            ref->ladr = SocketNtohl(addr.sin_addr.s_addr);
            ref->lprt = SocketNtohs(addr.sin_port);
        }

        ref->state = 3;
        ref->sendOff = 0;
        ref->recvLen = 12;
        ref->received = 12;
        unsigned char *p = ref->recvBuf;
        WriteHeader12(p, 0xffffffff, 0xffffffff);
    }

    if (ref->ssl == 0)
    {
        return;
    }

    ProtoSSLUpdate(ref->ssl);

    if (ref->sendLen > 0 && ref->sendOff != ref->sendLen)
    {
        res = ProtoSSLSend(ref->ssl, (const char *)ref->sendBuf + ref->sendOff, ref->sendLen - ref->sendOff);
        if (res < 0)
        {
            ProtoSSLDestroy(ref->ssl);
            ref->ssl = 0;
            return;
        }
        if (res > 0)
        {
            ref->sendOff += res;
        }
        if (ref->sendOff == ref->sendLen)
        {
            ref->sendLen = 0;
            ref->sendOff = 0;
        }
    }

    if (ref->recvLen == 0)
    {
        res = ProtoSSLRecv(ref->ssl, (char *)(ref->recvHdr + ref->received), 12 - ref->received);
        if (res < 0)
        {
            ProtoSSLDestroy(ref->ssl);
            ref->ssl = 0;
            return;
        }
        if (res > 0)
        {
            ref->received += res;
        }
        if (ref->received == 12)
        {
            unsigned char *hdr = ref->recvHdr;
            ProtoAriesSecureDecrypt(&ref->secureState, hdr, 12);
            int len = (((((hdr[8] << 8) | hdr[9]) << 8) | hdr[10]) << 8) | hdr[11];
            ref->recvLen = len;
            if (len < 12 || len > ref->recvMax)
            {
                ProtoSSLDestroy(ref->ssl);
                ref->ssl = 0;
                return;
            }
            memcpy(ref->recvBuf, hdr, ref->received);
            if (ref->received == ref->recvLen && ref->sendLen > 0 && ref->sendOff == ref->sendLen)
            {
                ref->sendOff = 0;
                ref->sendLen = 0;
            }
        }
    }

    if (ref->recvLen > 0 && ref->received < ref->recvLen)
    {
        res = ProtoSSLRecv(ref->ssl, (char *)(ref->recvBuf + ref->received), ref->recvLen - ref->received);
        if (res < 0)
        {
            ProtoSSLDestroy(ref->ssl);
            ref->ssl = 0;
            return;
        }
        if (res > 0)
        {
            ref->received += res;
        }
        if (ref->received == ref->recvLen)
        {
            ProtoAriesSecureDecrypt(&ref->secureState, ref->recvBuf + 12, ref->received - 12);
            if (ProtoAriesSecureVerify(&ref->secureState, ref->recvBuf, ref->recvLen) < 0)
            {
                ProtoSSLDestroy(ref->ssl);
                ref->ssl = 0;
                return;
            }
            int stripped = ProtoAriesSecureStrip(&ref->secureState, ref->recvLen);
            ref->received = stripped;
            ref->recvLen = stripped;
        }
        if (ref->received == ref->recvLen && ref->sendLen > 0 && ref->sendOff == ref->sendLen)
        {
            ref->sendOff = 0;
            ref->sendLen = 0;
        }
    }
}

// FUNCTION: 0x00446710
int ProtoAriesSend(ProtoAriesRef *ref, int type, int subtype, const char *data, int length)
{
    ProtoAriesUpdate(ref);
    if (length < 0)
        length = strlen(data) + 1;
    int size = ProtoAriesSecureGrow(&ref->secureState, length + 12);
    if (ProtoAriesCompactSendBuffer(ref, size) < size)
        return -1;
    unsigned char *out = ref->sendBuf + ref->sendLen;
    if (length > 0)
        memcpy(out + 12, data, length);
    ref->sendLen += size;
    out[8] = (size >> 24) & 0xff;
    out[9] = (size >> 16) & 0xff;
    out[10] = (size >> 8) & 0xff;
    out[11] = size & 0xff;
    out[0] = (type >> 24) & 0xff;
    out[1] = (type >> 16) & 0xff;
    out[2] = (type >> 8) & 0xff;
    out[3] = type & 0xff;
    out[4] = (subtype >> 24) & 0xff;
    out[5] = (subtype >> 16) & 0xff;
    out[6] = (subtype >> 8) & 0xff;
    out[7] = subtype & 0xff;
    ProtoAriesSecureSign(&ref->secureState, out, size);
    ProtoAriesSecureEncrypt(&ref->secureState, out, size);
    if (type == 0x40746963)
        ref->sendTicket = 0;
    ProtoAriesUpdate(ref);
    return 0;
}

// FUNCTION: 0x00446820
int ProtoAriesPeek(ProtoAriesRef *ref, unsigned int *type, unsigned int *subtype, const char **payload)
{
    int size = ref->recvLen;
    if (!size || ref->received != size)
    {
        if (!type && !subtype && !payload)
            return -1;
        ProtoAriesUpdate(ref);
        size = ref->recvLen;
        if (!size || ref->received != size)
            return -1;
    }
    unsigned char *data = ref->recvBuf;
    size = ref->recvLen - 12;
    char *content = (char *)data + 12;
    const char *body = content;
    if (size < 1)
        body = "";
    else
        content[size] = 0;
    if (type)
        *type = (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];
    if (subtype)
        *subtype = (data[4] << 24) | (data[5] << 16) | (data[6] << 8) | data[7];
    if (payload)
        *payload = body;
    return size;
}

// FUNCTION: 0x004468E0
int __cdecl ProtoAriesRecv(ProtoAriesRef *ref, unsigned int *type, unsigned int *subtype, void *out, int size)
{
    int result = ProtoAriesPeek(ref, type, subtype, 0);
    if (result >= 0)
    {
        if (size > result)
            size = result;
        if (out)
            memcpy(out, ref->recvBuf + 0xc, size);
        ref->recvLen = 0;
        ref->received = 0;
    }
    return result;
}

// FUNCTION: 0x00446940
int ProtoAriesConnect(ProtoAriesRef *ref, const char *name, unsigned int addr, int port)
{
    unsigned int key[8];
    unsigned int ticket[13];
    if (ref->ssl)
        return -1;
    ref->recvLen = 0;
    ref->received = 0;
    memset(&ref->peer, 0, sizeof(ref->peer));
    ref->peer.sin_family = AF_INET;
    ref->peer.sin_addr.s_addr = SocketHtonl(addr);
    ref->peer.sin_port = SocketHtons(port);
    if (name)
        ds_strnzcpy(ref->name, name, 64);
    else
        memset(ref->name, 0, 64);
    ref->state = 2;
    ref->nextKeepAlive = 0;
    ref->secure = 0;
    if (ref->sendTicket)
    {
        if (ProtoAriesGetSecureState(ref->key, key, ticket) > 0)
        {
            ProtoAriesSend(ref, 0x3f746963, 0, (const char *)ticket, 52);
            ProtoAriesSecureInit(&ref->secureState, (const unsigned char *)key);
            return 0;
        }
        ref->sendTicket = 0;
    }
    return 0;
}
} // namespace DirtySDK
