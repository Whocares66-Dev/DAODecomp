// TOOLCHAIN: rtm
// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <string.h>
#include "DirtySDK/Socket.h"

namespace DirtySDK
{
char g_socketInAddrBuf[20];

static __forceinline void formatOctet(char *&p, int n)
{
    if (n > 99)
    {
        *p++ = n / 100 + '0';
        n %= 100;
        *p++ = n / 10 + '0';
        n %= 10;
    }
    if (n > 9)
    {
        *p++ = n / 10 + '0';
        n %= 10;
    }
    *p++ = n + '0';
}

// FUNCTION: 0x0044A110
int SocketParseDottedQuad(sockaddr *record, const char *text)
{
    for (int i = 0; i < 4;)
    {
        record->sa_data[2 + i] = 0;
        while (*text >= '0' && *text <= '9')
        {
            record->sa_data[2 + i] = record->sa_data[2 + i] * 10 + (*text & 0xf);
            text++;
        }
        if (i < 3 && *text != '.')
        {
            record->sa_data[3] = 0;
            record->sa_data[2] = 0;
            record->sa_data[5] = 0;
            record->sa_data[4] = 0;
            return -1;
        }
        if (i < 3)
        {
            i += (*text == '.');
        }
        else
        {
            ++i;
        }
        ++text;
    }
    return 0;
}

// FUNCTION: 0x0044A180
char *SocketFormatDottedQuad(const unsigned char *addr, char *buf, int len)
{
    char *p = buf;
    if (len <= 0)
        return 0;
    if (len < 16)
    {
        *buf = 0;
        return 0;
    }
    formatOctet(p, addr[4]);
    *p++ = '.';
    formatOctet(p, addr[5]);
    *p++ = '.';
    formatOctet(p, addr[6]);
    *p++ = '.';
    formatOctet(p, addr[7]);
    __assume(p != 0);
    *p = 0;
    return buf;
}

// FUNCTION: 0x0044A3E0
unsigned short SocketHtons(unsigned short value)
{
    unsigned char lo = value;
    unsigned char hi = value >> 8;
    return (lo << 8) | hi;
}

// FUNCTION: 0x0044A3F0
unsigned int SocketHtonl(unsigned int value)
{
    unsigned char b0 = value;
    unsigned char b1 = value >> 8;
    unsigned char b2 = value >> 16;
    unsigned int result = (b0 << 8) | b1;
    result = (result << 8) | b2;
    return (result << 8) | (value >> 24);
}

// FUNCTION: 0x0044A410
unsigned short SocketNtohs(unsigned short value)
{
    unsigned char bytes[2];
    bytes[1] = value;
    bytes[0] = value >> 8;
    unsigned short result;
    memcpy(&result, bytes, sizeof(result));
    return result;
}

// FUNCTION: 0x0044A430
unsigned SocketNtohl(unsigned value)
{
    unsigned char bytes[4];
    bytes[3] = value;
    value >>= 8;
    bytes[2] = value;
    value >>= 8;
    bytes[1] = value;
    value >>= 8;
    bytes[0] = value;
    unsigned result;
    memcpy(&result, bytes, sizeof(result));
    return result;
}

// FUNCTION: 0x0044A460
char *SocketInAddrGetText(unsigned int address)
{
    sockaddr_in local;
    local.sin_addr.s_impno = address;
    address >>= 8;
    local.sin_addr.s_lh = address;
    address >>= 8;
    local.sin_addr.s_host = address;
    address >>= 8;
    local.sin_addr.s_net = address;
    SocketFormatDottedQuad((const unsigned char *)&local, g_socketInAddrBuf, sizeof(g_socketInAddrBuf));
    return g_socketInAddrBuf;
}
} // namespace DirtySDK
