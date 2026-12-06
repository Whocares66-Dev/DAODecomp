// Crc32.cpp: the original translation unit 0x004CA960..0x004CAA00
// (separate from ECFileAccess::Aliases 0x004C9E30..0x004CA95F: Crc32/Crc32Wide are Pass-1
// leaf functions that emitted before Aliases' Pass-2+ methods when combined).

#include "PCH/ResourcesPCH.h"

extern const unsigned int g_crc32Table[256];

// FUNCTION: 0x004CA960
unsigned int Crc32(const unsigned char *data, unsigned int len)
{
    unsigned int crc = 0xffffffff;
    unsigned int i = 0;
    unsigned int n = len;
    if (n > 0)
    {
        do
        {
            unsigned int low = crc & 0xff;
            unsigned int idx = data[i] ^ low;
            crc = (crc >> 8) ^ g_crc32Table[idx];
            i = i + 1;
        } while (i < n);
    }
    return ~crc;
}

// FUNCTION: 0x004CA9A0
unsigned int Crc32Wide(const void *data, int length)
{
    unsigned int crc = 0xFFFFFFFFu;
    unsigned int n = (unsigned int)(length * 2);
    if (n != 0)
    {
        const unsigned char *p = (const unsigned char *)data + 1;
        unsigned int count = ((n - 1) >> 1) + 1;
        do
        {
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[-1]];
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[0]];
            p += 2;
            --count;
        } while (count != 0);
    }
    return ~crc;
}
