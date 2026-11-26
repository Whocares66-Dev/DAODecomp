#include <intrin.h>
#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"

// From src/ThirdParty_DirtySDK/0x00448660_DirtySDK_SocketIdle.cpp
namespace DirtySDK
{
struct NetCrit;
struct Socket {
    Socket* next;
    Socket* closedNext;
    char pad[0x3c];
    unsigned last;
    unsigned interval;
    void* user;
    void(__cdecl* callback)(Socket*, int, void*);
};
struct SocketState {
    Socket* sockets;
    Socket* closed;
    char pad[0x1044];
    unsigned value;
};
unsigned __cdecl NetTick();
void __cdecl NetCritEnter(NetCrit*);
void __cdecl NetCritLeave(NetCrit*);
}
namespace FESL
{
void Free(void*, unsigned, unsigned);
}
namespace DirtySDK
{
// FUNCTION: 0x00448660
void SocketIdle(SocketState* state)
{
    unsigned now = NetTick();
    NetCritEnter(0);
    for (Socket* s = state->sockets; s; s = s->next) {
        if (s->interval && s->callback && s->last != (unsigned)-1 && now - s->last > s->interval) {
            s->last = -1;
            s->callback(s, 0, s->user);
            now = NetTick();
            s->last = now;
        }
    }
    Socket* s = state->closed;
    while (s) {
        state->closed = s->closedNext;
        FESL::Free(s, 0x64736f63, state->value);
        s = state->closed;
    }
    NetCritLeave(0);
}
}

// From src/ThirdParty_DirtySDK/0x0044A110_DirtySDK_SocketParseDottedQuad.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044A110
int SocketParseDottedQuad(unsigned char* record, const char* text)
{
    for (int i = 0; i < 4;) {
        record[4 + i] = 0;
        while (*text >= '0' && *text <= '9') {
            record[4 + i] = record[4 + i] * 10 + (*text & 0xf);
            text++;
        }
        if (i < 3 && *text != '.') {
            record[5] = 0;
            record[4] = 0;
            record[7] = 0;
            record[6] = 0;
            return -1;
        }
        if (i < 3) {
            i += (*text == '.');
        } else {
            ++i;
        }
        ++text;
    }
    return 0;
}
}

// From src/ThirdParty_DirtySDK/0x0044A180_DirtySDK_SocketFormatDottedQuad.cpp
#pragma intrinsic(_ReadWriteBarrier)
namespace DirtySDK
{
template <bool last> __forceinline void format(char*& p, int n)
{
    if (n > 99) {
        *p++ = (char)(n / 100 + '0');
        n %= 100;
        *p++ = (char)(n / 10 + '0');
        n %= 10;
    }
    if (n > 9) {
        *p++ = (char)(n / 10 + '0');
        n %= 10;
    }
    *p = (char)(n + '0');
    if (last)
        _ReadWriteBarrier();
    ++p;
}
// FUNCTION: 0x0044A180
char* SocketFormatDottedQuad(const unsigned char* addr, char* buf, int len)
{
    char* p = buf;
    if (len <= 0)
        return 0;
    if (len < 16) {
        *buf = 0;
        return 0;
    }
    format<false>(p, addr[4]);
    *p++ = '.';
    format<false>(p, addr[5]);
    *p++ = '.';
    format<false>(p, addr[6]);
    *p++ = '.';
    format<true>(p, addr[7]);
    __assume(p != 0);
    *p = 0;
    return buf;
}
}

// From src/ThirdParty_DirtySDK/0x0044A3E0_DirtySDK_SocketHtons.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044A3E0
unsigned short SocketHtons(unsigned short value)
{
    return (unsigned short)(((unsigned char)value << 8) | (unsigned char)(value >> 8));
}
}

// From src/ThirdParty_DirtySDK/0x0044A3F0_DirtySDK_SocketHtonl.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044A3F0
unsigned int SocketHtonl(unsigned int value)
{
    return value >> 24
        | (((((unsigned char)value << 8) | (unsigned char)(value >> 8)) << 8 | (unsigned char)(value >> 16)) << 8);
}
}

// From src/ThirdParty_DirtySDK/0x0044A410_DirtySDK_SocketNtohs.cpp
namespace DirtySDK
{
union SocketWord {
    unsigned short word;
    struct {
        unsigned char lo;
        unsigned char hi;
    } bytes;
};

// FUNCTION: 0x0044A410
unsigned short SocketNtohs(unsigned short value)
{
    SocketWord result;
    result.bytes.hi = (unsigned char)value;
    result.bytes.lo = (unsigned char)(value >> 8);
    return result.word;
}
}

// From src/ThirdParty_DirtySDK/0x0044A430_DirtySDK_SocketNtohl.cpp
namespace DirtySDK
{
// FUNCTION: 0x0044A430
unsigned SocketNtohl(volatile unsigned value)
{
    unsigned char* bytes = (unsigned char*)&value;
    unsigned v = value;
    bytes[3] = (unsigned char)v;
    v >>= 8;
    bytes[2] = (unsigned char)v;
    v >>= 8;
    bytes[1] = (unsigned char)v;
    v >>= 8;
    bytes[0] = (unsigned char)v;
    return value;
}
}

// From src/ThirdParty_DirtySDK/0x0044A460_DirtySDK_SocketInAddrGetText.cpp
namespace DirtySDK
{
extern char DAT_00C1E608;
void SocketFormatDottedQuad(unsigned char* address, char* text, int size);
// FUNCTION: 0x0044A460
char* SocketInAddrGetText(unsigned int address)
{
    int local[4];
    unsigned char* p = (unsigned char*)local;
    unsigned char* q = p + 4;
    q[3] = (unsigned char)address;
    address >>= 8;
    q[2] = (unsigned char)address;
    address >>= 8;
    q[1] = (unsigned char)address;
    address >>= 8;
    q[0] = (unsigned char)address;
    SocketFormatDottedQuad(p, &DAT_00C1E608, 20);
    return &DAT_00C1E608;
}
}

// From src/ThirdParty_DirtySDK/0x00448710_DirtySDK_SocketRecvDone.cpp
namespace DirtySDK {

struct SocketRec {
    SocketRec* next;
    SocketRec* closedNext;
    int family;
    int type;
    int protocol;
    char pad14[0x2c];
    unsigned int callMask;
    unsigned int callLast;
    unsigned int callInterval;
    void* callRef;
    void (__cdecl* callback)(SocketRec*, int, void*);
    char pad54[0x4e];
    unsigned char recvAddr[4];
};

// FUNCTION: 0x00448710
static void SocketRecvDone(SocketRec* sock) {
    if (sock->type != 1) {
        unsigned int tick = NetTick();
        sock->recvAddr[3] = (unsigned char)tick;
        tick >>= 8;
        sock->recvAddr[2] = (unsigned char)tick;
        tick >>= 8;
        sock->recvAddr[1] = (unsigned char)tick;
        tick >>= 8;
        sock->recvAddr[0] = (unsigned char)tick;
    }
    if (sock->callLast != (unsigned int)-1 && sock->callback != 0 && (sock->callMask & 2) != 0) {
        sock->callLast = (unsigned int)-1;
        sock->callback(sock, 0, sock->callRef);
        sock->callLast = NetTick();
    }
}

void SocketClose(SocketRec* sock) {
    SocketRecvDone(sock);
}

}
