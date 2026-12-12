// TOOLCHAIN: rtm
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include "DirtySDK/Socket.h"

namespace DirtySDK
{
union SocketWord {
    unsigned short word;
    struct
    {
        unsigned char lo;
        unsigned char hi;
    } bytes;
};

} // namespace DirtySDK

namespace DirtySDK
{
char g_socketInAddrBuf[20];

static __forceinline void formatOctet(char *&p, int n)
{
    if (n > 99)
    {
        *p++ = (char)(n / 100 + '0');
        n %= 100;
        *p++ = (char)(n / 10 + '0');
        n %= 10;
    }
    if (n > 9)
    {
        *p++ = (char)(n / 10 + '0');
        n %= 10;
    }
    *p = (char)(n + '0');
    ++p;
}

static __forceinline void formatLastOctet(char *&p, int n)
{
    if (n > 99)
    {
        *p++ = (char)(n / 100 + '0');
        n %= 100;
        *p++ = (char)(n / 10 + '0');
        n %= 10;
    }
    if (n > 9)
    {
        *p++ = (char)(n / 10 + '0');
        n %= 10;
    }
    *p = (char)(n + '0');
    ++p;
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
    formatLastOctet(p, addr[7]);
    __assume(p != 0);
    *p = 0;
    return buf;
}

// FUNCTION: 0x0044A3E0
unsigned short SocketHtons(unsigned short value)
{
    return (unsigned short)(((unsigned char)value << 8) | (unsigned char)(value >> 8));
}

// FUNCTION: 0x0044A3F0
unsigned int SocketHtonl(unsigned int value)
{
    return value >> 24 |
           (((((unsigned char)value << 8) | (unsigned char)(value >> 8)) << 8 | (unsigned char)(value >> 16)) << 8);
}

// FUNCTION: 0x0044A410
unsigned short SocketNtohs(unsigned short value)
{
    SocketWord result;
    result.bytes.hi = (unsigned char)value;
    result.bytes.lo = (unsigned char)(value >> 8);
    return result.word;
}

// FUNCTION: 0x0044A430
unsigned SocketNtohl(volatile unsigned value)
{
    unsigned char *bytes = (unsigned char *)&value;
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

// FUNCTION: 0x0044A460
char *SocketInAddrGetText(unsigned int address)
{
    int local[4];
    unsigned char *p = (unsigned char *)local;
    unsigned char *q = p + 4;
    q[3] = (unsigned char)address;
    address >>= 8;
    q[2] = (unsigned char)address;
    address >>= 8;
    q[1] = (unsigned char)address;
    address >>= 8;
    q[0] = (unsigned char)address;
    SocketFormatDottedQuad(p, g_socketInAddrBuf, 20);
    return g_socketInAddrBuf;
}
} // namespace DirtySDK
